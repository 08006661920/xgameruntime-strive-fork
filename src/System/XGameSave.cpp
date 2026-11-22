/*
 * Xbox Game runtime Library
 *  GDK Component: System API -> XGameSave
 *
 * C++ port of the C xgameruntime (Xodus fork), tested with Guilty Gear -Strive-.
 * Saves on disk, no cloud:
 *   %LOCALAPPDATA%\XodusSaves\<configurationId>\<container>\<blob name in hex>.blob
 *   %LOCALAPPDATA%\XodusSaves\<configurationId>\<container>\.displayname
 * Same format as the C DLL: existing saves are read as they are.
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301, USA
 */

#include "AsyncResult.h"

#include <atomic>
#include <cstdio>
#include <cstring>
#include <memory>
#include <new>
#include <string>
#include <vector>

static constexpr HRESULT E_GS_INVALID_CONTAINER_NAME    = static_cast<HRESULT>(0x80830001);
static constexpr HRESULT E_GS_PROVIDED_BUFFER_TOO_SMALL = static_cast<HRESULT>(0x80830007);
static constexpr HRESULT E_GS_BLOB_NOT_FOUND            = static_cast<HRESULT>(0x80830008);

static constexpr INT64 RemainingQuota = 256ll * 1024 * 1024;

static const char *str_or_null( const char *s ) { return s ? s : "(null)"; }

// ------------------------------------------------------------------ handles

struct XGameSaveProvider
{
    std::string root;
};

struct XGameSaveContainer
{
    XGameSaveProvider *provider;
    std::string name;
    std::string path;
};

struct XGameSaveUpdate
{
    struct Op
    {
        std::string name;
        std::vector<UINT8> data;
        bool remove;
    };

    XGameSaveContainer *container;
    std::string displayName;
    std::vector<Op> ops;
};

// ------------------------------------------------------------------ disk

namespace
{
    // Name that is valid as a Windows folder.
    std::string Sanitize( const char *in )
    {
        std::string out( in );
        for (char &c : out)
            if (strchr( "\\/:*?\"<>|", c )) c = '_';
        return out.substr( 0, 255 );
    }

    void MakeDirs( const std::string &path )
    {
        for (size_t i = 3; i < path.size(); i++)
            if (path[i] == '\\') CreateDirectoryA( path.substr( 0, i ).c_str(), nullptr );
        CreateDirectoryA( path.c_str(), nullptr );
    }

    // Blobs are stored as <hex-name>.blob to keep the exact name.
    std::string BlobFile( const XGameSaveContainer *c, const std::string &name )
    {
        std::string hex;
        char byte[3];
        for (size_t i = 0; i < name.size() && i < 255; i++)
        {
            snprintf( byte, sizeof(byte), "%02x", static_cast<UINT8>(name[i]) );
            hex += byte;
        }
        return c->path + "\\" + hex + ".blob";
    }

    bool BlobNameFromFile( const char *file, std::string &name )
    {
        size_t n = strlen( file );
        if (n < 5 || strcmp( file + n - 5, ".blob" ) || (n - 5) % 2) return false;
        name.clear();
        for (size_t i = 0; i + 5 < n; i += 2)
        {
            unsigned v;
            if (sscanf( file + i, "%2x", &v ) != 1) return false;
            name += static_cast<char>(v);
        }
        return true;
    }

    bool ReadFile( const std::string &path, std::vector<UINT8> &data )
    {
        FILE *f = fopen( path.c_str(), "rb" );
        if (!f) return false;
        fseek( f, 0, SEEK_END );
        long n = ftell( f );
        fseek( f, 0, SEEK_SET );
        data.resize( n > 0 ? n : 0 );
        data.resize( fread( data.data(), 1, data.size(), f ) );
        fclose( f );
        return true;
    }

    // Walks the files in `dir` matching `pattern`; fn returns false to stop.
    template <typename Fn>
    void ForEachFile( const std::string &dir, const char *pattern, Fn fn )
    {
        WIN32_FIND_DATAA fd;
        HANDLE h = FindFirstFileA( (dir + "\\" + pattern).c_str(), &fd );
        if (h == INVALID_HANDLE_VALUE) return;
        do
        {
            if (!fn( fd )) break;
        } while (FindNextFileA( h, &fd ));
        FindClose( h );
    }

    struct ContainerInfo
    {
        XGameSaveContainerInfo info;
        std::string displayName;
    };

    bool LoadContainerInfo( const XGameSaveProvider *provider, const std::string &folder, ContainerInfo &out )
    {
        std::string dir = provider->root + "\\" + folder;
        if (GetFileAttributesA( dir.c_str() ) == INVALID_FILE_ATTRIBUTES) return false;

        out.info = {};
        ULARGE_INTEGER last{};
        ForEachFile( dir, "*.blob", [&]( const WIN32_FIND_DATAA &fd ) {
            ULARGE_INTEGER t;
            out.info.blobCount++;
            out.info.totalSize += (static_cast<UINT64>(fd.nFileSizeHigh) << 32) | fd.nFileSizeLow;
            t.LowPart = fd.ftLastWriteTime.dwLowDateTime;
            t.HighPart = fd.ftLastWriteTime.dwHighDateTime;
            if (t.QuadPart > last.QuadPart) last = t;
            return true;
        } );
        if (last.QuadPart) out.info.lastModifiedTime = static_cast<time_t>((last.QuadPart - 116444736000000000ull) / 10000000);

        std::vector<UINT8> display;
        out.displayName = ReadFile( dir + "\\.displayname", display ) ? std::string( display.begin(), display.end() ) : std::string();
        return true;
    }

    // Blobs read into memory, ready to be copied into the game's buffer.
    struct BlobList
    {
        std::vector<std::pair<std::string, std::vector<UINT8>>> blobs;

        SIZE_T Size() const
        {
            SIZE_T s = blobs.size() * sizeof(XGameSaveBlob);
            for (auto &b : blobs) s += b.first.size() + 1 + b.second.size();
            return s;
        }

        // [XGameSaveBlob x n][names][data], with pointers into the same buffer.
        UINT32 Write( void *buffer, SIZE_T size ) const
        {
            if (size < Size()) return 0;
            auto *out = static_cast<XGameSaveBlob *>(buffer);
            char *p = reinterpret_cast<char *>(out + blobs.size());
            for (size_t i = 0; i < blobs.size(); i++)
            {
                memcpy( p, blobs[i].first.c_str(), blobs[i].first.size() + 1 );
                out[i].info.name = p;
                out[i].info.size = static_cast<UINT32>(blobs[i].second.size());
                p += blobs[i].first.size() + 1;
            }
            for (size_t i = 0; i < blobs.size(); i++)
            {
                if (!blobs[i].second.empty()) memcpy( p, blobs[i].second.data(), blobs[i].second.size() );
                out[i].data = reinterpret_cast<UINT8 *>(p);
                p += blobs[i].second.size();
            }
            return static_cast<UINT32>(blobs.size());
        }
    };

    HRESULT EnumerateBlobs( XGameSaveContainer *c, const char *prefix, void *context, XGameSaveBlobInfoCallback *callback )
    {
        ForEachFile( c->path, "*.blob", [&]( const WIN32_FIND_DATAA &fd ) {
            std::string name;
            if (!BlobNameFromFile( fd.cFileName, name )) return true;
            if (prefix && name.compare( 0, strlen( prefix ), prefix )) return true;
            XGameSaveBlobInfo info{ name.c_str(), fd.nFileSizeLow };
            return callback( &info, context ) != FALSE;
        } );
        return S_OK;
    }

    // All blobs in the container, or only the requested ones (if one is missing: E_GS_BLOB_NOT_FOUND).
    HRESULT LoadBlobs( XGameSaveContainer *c, const char **names, UINT32 count, BlobList &list )
    {
        list.blobs.clear();
        if (names && count)
        {
            for (UINT32 i = 0; i < count; i++) list.blobs.emplace_back( names[i], std::vector<UINT8>() );
        }
        else
        {
            EnumerateBlobs( c, nullptr, &list, []( const XGameSaveBlobInfo *info, void *ctx ) -> BOOLEAN {
                static_cast<BlobList *>(ctx)->blobs.emplace_back( info->name, std::vector<UINT8>() );
                return TRUE;
            } );
        }

        for (auto &b : list.blobs)
        {
            if (!ReadFile( BlobFile( c, b.first ), b.second ))
            {
                FIXME( "blob %s not found in %s\n", b.first.c_str(), c->path.c_str() );
                list.blobs.clear();
                return E_GS_BLOB_NOT_FOUND;
            }
        }
        return S_OK;
    }

    HRESULT InitializeProvider( const char *configurationId, XGameSaveProviderHandle *provider )
    {
        if (!provider) return E_POINTER;

        char base[MAX_PATH];
        if (!GetEnvironmentVariableA( "LOCALAPPDATA", base, sizeof(base) )) strcpy( base, "C:\\users\\Public" );

        auto *p = new (std::nothrow) XGameSaveProvider;
        if (!p) return E_OUTOFMEMORY;
        p->root = std::string( base ) + "\\XodusSaves\\" + Sanitize( configurationId && *configurationId ? configurationId : "default" );
        MakeDirs( p->root );
        FIXME( "provider %p at %s\n", p, p->root.c_str() );
        *provider = p;
        return S_OK;
    }

    HRESULT DeleteContainer( XGameSaveProviderHandle provider, const char *containerName )
    {
        if (!provider || !containerName) return E_INVALIDARG;
        std::string dir = provider->root + "\\" + Sanitize( containerName );
        ForEachFile( dir, "*", [&]( const WIN32_FIND_DATAA &fd ) {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) DeleteFileA( (dir + "\\" + fd.cFileName).c_str() );
            return true;
        } );
        RemoveDirectoryA( dir.c_str() );
        return S_OK;
    }

    HRESULT SubmitUpdate( XGameSaveUpdateHandle update )
    {
        if (!update) return E_INVALIDARG;
        const XGameSaveContainer *c = update->container;
        MakeDirs( c->path );

        for (auto &op : update->ops)
        {
            std::string path = BlobFile( c, op.name );
            if (op.remove)
            {
                DeleteFileA( path.c_str() );
                continue;
            }
            // Written to a .tmp and then replaced: an interruption halfway doesn't leave a broken blob.
            std::string tmp = path + ".tmp";
            FILE *f = fopen( tmp.c_str(), "wb" );
            if (!f) return E_FAIL;
            bool ok = fwrite( op.data.data(), 1, op.data.size(), f ) == op.data.size();
            fclose( f );
            if (!ok || !MoveFileExA( tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING )) return E_FAIL;
        }

        if (!update->displayName.empty())
        {
            if (FILE *f = fopen( (c->path + "\\.displayname").c_str(), "wb" ))
            {
                fputs( update->displayName.c_str(), f );
                fclose( f );
            }
        }
        FIXME( "saved %Iu changes in %s\n", update->ops.size(), c->path.c_str() );
        return S_OK;
    }
}

// ------------------------------------------------------------------ interface

class XGameSaveImpl :
    public IXGameSaveImpl3
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXGameSaveImpl ) ||
             iid == __uuidof( IXGameSaveImpl2 ) ||
             iid == __uuidof( IXGameSaveImpl3 ) )
        {
            AddRef();
            *out = static_cast<IXGameSaveImpl3 *>(this);
            return S_OK;
        }

        FIXME( "%s not implemented, returning E_NOINTERFACE.\n", debugstr_guid( &iid ) );
        return E_NOINTERFACE;
    }

    ULONG WINAPI AddRef() noexcept override
    {
        ULONG curr = static_cast<ULONG>(++ref);
        TRACE( "iface %p increasing refcount to %lu.\n", this, curr );
        return curr;
    }

    ULONG WINAPI Release() noexcept override
    {
        ULONG curr = static_cast<ULONG>(--ref);
        TRACE( "iface %p decreasing refcount to %lu.\n", this, curr );
        // Polymorphic classes should not be deleted.
        return curr;
    }

    // ------------------------------------------------------------ IXGameSaveImpl

    HRESULT WINAPI XGameSaveInitializeProvider( XUserHandle requestingUser, const char *configurationId, BOOLEAN syncOnDemand, XGameSaveProviderHandle *provider ) override
    {
        TRACE( "requestingUser %p, configurationId %s, syncOnDemand %d, provider %p.\n", requestingUser, str_or_null( configurationId ), syncOnDemand, provider );
        return InitializeProvider( configurationId, provider );
    }

    HRESULT WINAPI XGameSaveInitializeProviderAsync( XUserHandle requestingUser, const char *configurationId, BOOLEAN syncOnDemand, XAsyncBlock *async ) override
    {
        TRACE( "requestingUser %p, configurationId %s, syncOnDemand %d, async %p.\n", requestingUser, str_or_null( configurationId ), syncOnDemand, async );
        XGameSaveProviderHandle provider = nullptr;
        HRESULT hr = InitializeProvider( configurationId, &provider );
        return AsyncBeginWithResult( async, InitIdentity, "XGameSaveInitializeProviderAsync", hr, &provider, sizeof(provider) );
    }

    HRESULT WINAPI XGameSaveInitializeProviderResult( XAsyncBlock *async, XGameSaveProviderHandle *provider ) override
    {
        TRACE( "async %p, provider %p.\n", async, provider );
        if (!provider) return E_POINTER;
        return ::XAsyncGetResult( async, InitIdentity, sizeof(*provider), provider, nullptr );
    }

    void WINAPI XGameSaveCloseProvider( XGameSaveProviderHandle provider ) override
    {
        TRACE( "provider %p.\n", provider );
        delete provider;
    }

    HRESULT WINAPI XGameSaveGetRemainingQuota( XGameSaveProviderHandle provider, INT64 *remainingQuota ) override
    {
        TRACE( "provider %p, remainingQuota %p.\n", provider, remainingQuota );
        if (!remainingQuota) return E_POINTER;
        *remainingQuota = RemainingQuota;
        return S_OK;
    }

    HRESULT WINAPI XGameSaveGetRemainingQuotaAsync( XGameSaveProviderHandle provider, XAsyncBlock *async ) override
    {
        TRACE( "provider %p, async %p.\n", provider, async );
        return AsyncBeginWithValue( async, QuotaIdentity, "XGameSaveGetRemainingQuotaAsync", RemainingQuota );
    }

    HRESULT WINAPI XGameSaveGetRemainingQuotaResult( XAsyncBlock *async, INT64 *remainingQuota ) override
    {
        TRACE( "async %p, remainingQuota %p.\n", async, remainingQuota );
        if (!remainingQuota) return E_POINTER;
        return ::XAsyncGetResult( async, QuotaIdentity, sizeof(*remainingQuota), remainingQuota, nullptr );
    }

    HRESULT WINAPI XGameSaveDeleteContainer( XGameSaveProviderHandle provider, const char *containerName ) override
    {
        TRACE( "provider %p, containerName %s.\n", provider, str_or_null( containerName ) );
        return DeleteContainer( provider, containerName );
    }

    HRESULT WINAPI XGameSaveDeleteContainerAsync( XGameSaveProviderHandle provider, const char *containerName, XAsyncBlock *async ) override
    {
        TRACE( "provider %p, containerName %s, async %p.\n", provider, str_or_null( containerName ), async );
        HRESULT hr = DeleteContainer( provider, containerName );
        return AsyncBeginWithResult( async, DeleteIdentity, "XGameSaveDeleteContainerAsync", hr, nullptr, 0 );
    }

    HRESULT WINAPI XGameSaveDeleteContainerResult( XAsyncBlock *async ) override
    {
        TRACE( "async %p.\n", async );
        return ::XAsyncGetResult( async, DeleteIdentity, 0, nullptr, nullptr );
    }

    HRESULT WINAPI XGameSaveGetContainerInfo( XGameSaveProviderHandle provider, const char *containerName, void *context, XGameSaveContainerInfoCallback *callback ) override
    {
        TRACE( "provider %p, containerName %s, context %p, callback %p.\n", provider, str_or_null( containerName ), context, callback );
        if (!provider || !containerName || !callback) return E_INVALIDARG;

        ContainerInfo ci;
        if (!LoadContainerInfo( provider, Sanitize( containerName ), ci ))
        {
            FIXME( "container %s does not exist\n", containerName );
            return S_OK;
        }
        ci.info.name = containerName;
        ci.info.displayName = ci.displayName.c_str();
        callback( &ci.info, context );
        return S_OK;
    }

    HRESULT WINAPI XGameSaveEnumerateContainerInfo( XGameSaveProviderHandle provider, void *context, XGameSaveContainerInfoCallback *callback ) override
    {
        TRACE( "provider %p, context %p, callback %p.\n", provider, context, callback );
        return XGameSaveEnumerateContainerInfoByName( provider, nullptr, context, callback );
    }

    HRESULT WINAPI XGameSaveEnumerateContainerInfoByName( XGameSaveProviderHandle provider, const char *containerNamePrefix, void *context, XGameSaveContainerInfoCallback *callback ) override
    {
        TRACE( "provider %p, containerNamePrefix %s, context %p, callback %p.\n", provider, str_or_null( containerNamePrefix ), context, callback );
        if (!provider || !callback) return E_INVALIDARG;

        ForEachFile( provider->root, "*", [&]( const WIN32_FIND_DATAA &fd ) {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || fd.cFileName[0] == '.') return true;
            if (containerNamePrefix && strncmp( fd.cFileName, containerNamePrefix, strlen( containerNamePrefix ) )) return true;
            ContainerInfo ci;
            if (!LoadContainerInfo( provider, fd.cFileName, ci )) return true;
            ci.info.name = fd.cFileName;
            ci.info.displayName = ci.displayName.c_str();
            return callback( &ci.info, context ) != FALSE;
        } );
        return S_OK;
    }

    HRESULT WINAPI XGameSaveCreateContainer( XGameSaveProviderHandle provider, const char *containerName, XGameSaveContainerHandle *containerContext ) override
    {
        TRACE( "provider %p, containerName %s, containerContext %p.\n", provider, str_or_null( containerName ), containerContext );
        if (!provider || !containerName || !*containerName || !containerContext) return E_GS_INVALID_CONTAINER_NAME;

        auto *c = new (std::nothrow) XGameSaveContainer{ provider, containerName, provider->root + "\\" + Sanitize( containerName ) };
        if (!c) return E_OUTOFMEMORY;
        *containerContext = c;
        return S_OK;
    }

    void WINAPI XGameSaveCloseContainer( XGameSaveContainerHandle context ) override
    {
        TRACE( "context %p.\n", context );
        delete context;
    }

    HRESULT WINAPI XGameSaveEnumerateBlobInfo( XGameSaveContainerHandle container, void *context, XGameSaveBlobInfoCallback *callback ) override
    {
        TRACE( "container %p, context %p, callback %p.\n", container, context, callback );
        if (!container || !callback) return E_INVALIDARG;
        return EnumerateBlobs( container, nullptr, context, callback );
    }

    HRESULT WINAPI XGameSaveEnumerateBlobInfoByName( XGameSaveContainerHandle container, const char *blobNamePrefix, void *context, XGameSaveBlobInfoCallback *callback ) override
    {
        TRACE( "container %p, blobNamePrefix %s, context %p, callback %p.\n", container, str_or_null( blobNamePrefix ), context, callback );
        if (!container || !callback) return E_INVALIDARG;
        return EnumerateBlobs( container, blobNamePrefix, context, callback );
    }

    HRESULT WINAPI XGameSaveReadBlobData( XGameSaveContainerHandle container, const char **blobNames, UINT32 *countOfBlobs, SIZE_T blobsSize, XGameSaveBlob *blobData ) override
    {
        TRACE( "container %p, blobNames %p, countOfBlobs %p, blobsSize %Iu, blobData %p.\n", container, blobNames, countOfBlobs, blobsSize, blobData );
        if (!container || !countOfBlobs || !blobData) return E_INVALIDARG;

        BlobList list;
        HRESULT hr = LoadBlobs( container, blobNames, *countOfBlobs, list );
        if (FAILED( hr )) return hr;
        if (blobsSize < list.Size()) return E_GS_PROVIDED_BUFFER_TOO_SMALL;
        *countOfBlobs = list.Write( blobData, blobsSize );
        return S_OK;
    }

    HRESULT WINAPI XGameSaveReadBlobDataAsync( XGameSaveContainerHandle container, const char **blobNames, UINT32 countOfBlobs, XAsyncBlock *async ) override
    {
        TRACE( "container %p, blobNames %p, countOfBlobs %u, async %p.\n", container, blobNames, countOfBlobs, async );
        if (!container || !async) return E_INVALIDARG;

        auto list = std::make_shared<BlobList>();
        HRESULT hr = LoadBlobs( container, blobNames, countOfBlobs, *list );
        return AsyncBeginWithWriter( async, ReadIdentity, "XGameSaveReadBlobDataAsync", hr, list->Size(),
                                     [list]( void *buffer, SIZE_T size ) { list->Write( buffer, size ); } );
    }

    HRESULT WINAPI XGameSaveReadBlobDataResult( XAsyncBlock *async, SIZE_T blobsSize, XGameSaveBlob *blobData, UINT32 *countOfBlobs ) override
    {
        TRACE( "async %p, blobsSize %Iu, blobData %p, countOfBlobs %p.\n", async, blobsSize, blobData, countOfBlobs );
        if (!countOfBlobs) return E_POINTER;

        SIZE_T used = 0;
        HRESULT hr = ::XAsyncGetResult( async, ReadIdentity, blobsSize, blobData, &used );
        // The buffer starts with the XGameSaveBlob array, followed by the first name.
        *countOfBlobs = 0;
        if (SUCCEEDED( hr ) && used && blobData)
            *countOfBlobs = static_cast<UINT32>((blobData[0].info.name - reinterpret_cast<const char *>(blobData)) / sizeof(XGameSaveBlob));
        return hr;
    }

    HRESULT WINAPI XGameSaveCreateUpdate( XGameSaveContainerHandle container, const char *containerDisplayName, XGameSaveUpdateHandle *updateContext ) override
    {
        TRACE( "container %p, containerDisplayName %s, updateContext %p.\n", container, str_or_null( containerDisplayName ), updateContext );
        if (!container || !updateContext) return E_INVALIDARG;

        auto *u = new (std::nothrow) XGameSaveUpdate{ container, containerDisplayName ? containerDisplayName : "", {} };
        if (!u) return E_OUTOFMEMORY;
        *updateContext = u;
        return S_OK;
    }

    void WINAPI XGameSaveCloseUpdate( XGameSaveUpdateHandle context ) override
    {
        TRACE( "context %p.\n", context );
        delete context;
    }

    HRESULT WINAPI XGameSaveSubmitBlobWrite( XGameSaveUpdateHandle updateContext, const char *blobName, UINT8 *data, SIZE_T byteCount ) override
    {
        TRACE( "updateContext %p, blobName %s, data %p, byteCount %Iu.\n", updateContext, str_or_null( blobName ), data, byteCount );
        if (!updateContext || !blobName || (byteCount && !data)) return E_INVALIDARG;
        updateContext->ops.push_back( { blobName, std::vector<UINT8>( data, data + byteCount ), false } );
        return S_OK;
    }

    HRESULT WINAPI XGameSaveSubmitBlobDelete( XGameSaveUpdateHandle updateContext, const char *blobName ) override
    {
        TRACE( "updateContext %p, blobName %s.\n", updateContext, str_or_null( blobName ) );
        if (!updateContext || !blobName) return E_INVALIDARG;
        updateContext->ops.push_back( { blobName, {}, true } );
        return S_OK;
    }

    HRESULT WINAPI XGameSaveSubmitUpdate( XGameSaveUpdateHandle updateContext ) override
    {
        TRACE( "updateContext %p.\n", updateContext );
        return SubmitUpdate( updateContext );
    }

    HRESULT WINAPI XGameSaveSubmitUpdateAsync( XGameSaveUpdateHandle updateContext, XAsyncBlock *async ) override
    {
        TRACE( "updateContext %p, async %p.\n", updateContext, async );
        HRESULT hr = SubmitUpdate( updateContext );
        return AsyncBeginWithResult( async, SubmitIdentity, "XGameSaveSubmitUpdateAsync", hr, nullptr, 0 );
    }

    HRESULT WINAPI XGameSaveSubmitUpdateResult( XAsyncBlock *async ) override
    {
        TRACE( "async %p.\n", async );
        return ::XAsyncGetResult( async, SubmitIdentity, 0, nullptr, nullptr );
    }

    // ------------------------------------------------------------ IXGameSaveImpl2 (XGameSaveFiles)

    HRESULT WINAPI XGameSaveFilesGetFolderWithUiAsync( XUserHandle requestingUser, const char *configurationId, XAsyncBlock *async ) override
    {
        FIXME( "requestingUser %p, configurationId %s, async %p stub!\n", requestingUser, str_or_null( configurationId ), async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameSaveFilesGetFolderWithUiResult( XAsyncBlock *async, SIZE_T folderSize, char *folderResult ) override
    {
        FIXME( "async %p, folderSize %Iu, folderResult %p stub!\n", async, folderSize, folderResult );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameSaveFilesGetRemainingQuota( XUserHandle userContext, const char *configurationId, INT64 *remainingQuota ) override
    {
        FIXME( "userContext %p, configurationId %s, remainingQuota %p stub!\n", userContext, str_or_null( configurationId ), remainingQuota );
        return E_NOTIMPL;
    }

private:
    // Async identities (any unique address will do).
    static inline const char InitIdentity[] = "XGameSaveInitializeProvider";
    static inline const char QuotaIdentity[] = "XGameSaveGetRemainingQuota";
    static inline const char DeleteIdentity[] = "XGameSaveDeleteContainer";
    static inline const char ReadIdentity[] = "XGameSaveReadBlobData";
    static inline const char SubmitIdentity[] = "XGameSaveSubmitUpdate";

    std::atomic_long ref{ 1 };
};

static XGameSaveImpl g_x_game_save;

IXGameSaveImpl *x_game_save_impl = static_cast<IXGameSaveImpl *>(&g_x_game_save);

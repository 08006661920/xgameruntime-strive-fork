/*
 * Xbox Game runtime Library
 *  GDK Component: System API -> XPersistentLocalStorage
 *
 * C++ port of the C xgameruntime (Xodus fork). Generated with tools/module_from_idl.py:
 * the methods are stubs that return the same values as the C version. Strive does not use this module.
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

#include "../private.h"

#include <atomic>

class XPersistentLocalStorageImpl :
    public IXPersistentLocalStorageImpl3
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXPersistentLocalStorageImpl ) ||
             iid == __uuidof( IXPersistentLocalStorageImpl2 ) ||
             iid == __uuidof( IXPersistentLocalStorageImpl3 ) )
        {
            AddRef();
            *out = static_cast<IXPersistentLocalStorageImpl3 *>(this);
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

    // ------------------------------------------------------------ IXPersistentLocalStorageImpl

    HRESULT WINAPI XPersistentLocalStorageGetPathSize( SIZE_T *pathSize ) override
    {
        FIXME( "pathSize %p stub!\n", pathSize );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XPersistentLocalStorageGetPath( SIZE_T pathSize, char *path, SIZE_T *pathUsed ) override
    {
        FIXME( "path %p, pathUsed %p stub!\n", path, pathUsed );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XPersistentLocalStorageGetSpaceInfo( XPersistentLocalStorageSpaceInfo *info ) override
    {
        FIXME( "info %p stub!\n", info );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XPersistentLocalStoragePromptUserForSpaceAsync( UINT64 requestedBytes, XAsyncBlock *asyncBlock ) override
    {
        FIXME( "asyncBlock %p stub!\n", asyncBlock );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XPersistentLocalStoragePromptUserForSpaceResult( XAsyncBlock *asyncBlock ) override
    {
        FIXME( "asyncBlock %p stub!\n", asyncBlock );
        return E_NOTIMPL;
    }


    // ------------------------------------------------------------ IXPersistentLocalStorageImpl2


    // ------------------------------------------------------------ IXPersistentLocalStorageImpl3

    HRESULT WINAPI XPersistentLocalStorageMountForPackage( const char *packageIdentifier, XPackageMountHandle *mountHandle ) override
    {
        FIXME( "packageIdentifier %p, mountHandle %p stub!\n", packageIdentifier, mountHandle );
        return E_NOTIMPL;
    }

private:
    std::atomic_long ref{ 1 };
};

static XPersistentLocalStorageImpl g_x_persistent_local_storage;

IXPersistentLocalStorageImpl3 *x_persistent_local_storage_impl = static_cast<IXPersistentLocalStorageImpl3 *>(&g_x_persistent_local_storage);

/*
 * Xbox Game runtime Library
 *  GDK Component: Package API -> XPackage
 *
 * C++ port of the C xgameruntime (Xodus fork), tested with Guilty Gear -Strive-.
 * The game runs fully installed (extracted msixvc): no pending chunks and no mounts.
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
#include <cstdio>
#include <cstring>

static constexpr SIZE_T PackageIdentifierBytes = 33; // XPACKAGE_IDENTIFIER_MAX_LENGTH

static const char *str_or_null( const char *s ) { return s ? s : "(null)"; }

// 32-character identifier built from XODUS_TITLE_ID, left-padded with zeros.
static void CurrentPackageIdentifier( char (&id)[PackageIdentifierBytes] )
{
    char title[16] = "0";
    GetEnvironmentVariableA( "XODUS_TITLE_ID", title, sizeof(title) );
    snprintf( id, sizeof(id), "%32s", title );
    for (char *c = id; *c == ' '; c++) *c = '0';
}

// The installation monitor is a dummy handle: everything is installed.
static int g_dummy_monitor;

class XPackageImpl :
    public IXPackageImpl4
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXPackageImpl ) ||
             iid == __uuidof( IXPackageImpl2 ) ||
             iid == __uuidof( IXPackageImpl3 ) ||
             iid == __uuidof( IXPackageImpl4 ) )
        {
            AddRef();
            *out = static_cast<IXPackageImpl4 *>(this);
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

    // ------------------------------------------------------------ IXPackageImpl

    HRESULT WINAPI XPackageGetCurrentProcessPackageIdentifier( SIZE_T bufferSize, char *buffer ) override
    {
        TRACE( "bufferSize %Iu, buffer %p.\n", bufferSize, buffer );
        if (!buffer) return E_POINTER;
        if (bufferSize < PackageIdentifierBytes) return E_NOT_SUFFICIENT_BUFFER;

        char id[PackageIdentifierBytes];
        CurrentPackageIdentifier( id );
        memcpy( buffer, id, sizeof(id) );
        return S_OK;
    }

    BOOLEAN WINAPI XPackageIsPackagedProcess() override
    {
        // The game runs from its package, like a Store install. With FALSE, Strive turns online off.
        TRACE( "-> TRUE.\n" );
        return TRUE;
    }

    HRESULT WINAPI XPackageCreateInstallationMonitor( const char *packageIdentifier, UINT32 selectorCount, XPackageChunkSelector *selectors, UINT32 minimumUpdateIntervalMs, XTaskQueueHandle queue, XPackageInstallationMonitorHandle *installationMonitor ) override
    {
        TRACE( "packageIdentifier %s, selectorCount %u, installationMonitor %p.\n", str_or_null( packageIdentifier ), selectorCount, installationMonitor );
        if (!installationMonitor) return E_POINTER;
        *installationMonitor = reinterpret_cast<XPackageInstallationMonitorHandle>(&g_dummy_monitor);
        return S_OK;
    }

    void WINAPI XPackageCloseInstallationMonitorHandle( XPackageInstallationMonitorHandle installationMonitor ) override
    {
        TRACE( "installationMonitor %p.\n", installationMonitor );
    }

    void WINAPI XPackageGetInstallationProgress( XPackageInstallationMonitorHandle installationMonitor, XPackageInstallationProgress *progress ) override
    {
        TRACE( "installationMonitor %p, progress %p -> fully installed.\n", installationMonitor, progress );
        if (!progress) return;
        progress->totalBytes = progress->installedBytes = progress->launchBytes = 1;
        progress->launchable = TRUE;
        progress->completed = TRUE;
    }

    BOOLEAN WINAPI XPackageUpdateInstallationMonitor( XPackageInstallationMonitorHandle installationMonitor ) override
    {
        TRACE( "installationMonitor %p.\n", installationMonitor );
        return FALSE; // no changes
    }

    HRESULT WINAPI XPackageRegisterInstallationProgressChanged( XPackageInstallationMonitorHandle installationMonitor, void *context, XPackageInstallationProgressCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        TRACE( "installationMonitor %p (no events: already installed).\n", installationMonitor );
        if (token) token->token = 4;
        return S_OK;
    }

    BOOLEAN WINAPI XPackageUnregisterInstallationProgressChanged( XPackageInstallationMonitorHandle installationMonitor, XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        TRACE( "installationMonitor %p, wait %d.\n", installationMonitor, wait );
        return TRUE;
    }

    HRESULT WINAPI XPackageGetUserLocale( SIZE_T localeSize, char *locale ) override
    {
        TRACE( "localeSize %Iu, locale %p.\n", localeSize, locale );
        if (!locale) return E_POINTER;

        WCHAR name[LOCALE_NAME_MAX_LENGTH];
        if (!GetUserDefaultLocaleName( name, LOCALE_NAME_MAX_LENGTH )) wcscpy( name, L"en-US" );
        if (!WideCharToMultiByte( CP_UTF8, 0, name, -1, locale, static_cast<int>(localeSize), nullptr, nullptr ))
            return E_NOT_SUFFICIENT_BUFFER;
        return S_OK;
    }

    HRESULT WINAPI XPackageFindChunkAvailability( const char *packageIdentifier, UINT32 selectorCount, XPackageChunkSelector *selectors, XPackageChunkAvailability *availability ) override
    {
        TRACE( "packageIdentifier %s, selectorCount %u -> Ready.\n", str_or_null( packageIdentifier ), selectorCount );
        if (!availability) return E_POINTER;
        *availability = XPackageChunkAvailability::Ready;
        return S_OK;
    }

    HRESULT WINAPI XPackageEnumerateChunkAvailability( const char *packageIdentifier, XPackageChunkSelectorType type, void *context, XPackageChunkAvailabilityCallback *callback ) override
    {
        FIXME( "packageIdentifier %s, type %u, context %p, callback %p stub!\n", str_or_null( packageIdentifier ), static_cast<UINT32>(type), context, callback );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XPackageChangeChunkInstallOrder( const char *packageIdentifier, UINT32 selectorCount, XPackageChunkSelector *selectors ) override
    {
        FIXME( "packageIdentifier %s, selectorCount %u stub!\n", str_or_null( packageIdentifier ), selectorCount );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XPackageInstallChunks( const char *packageIdentifier, UINT32 selectorCount, XPackageChunkSelector *selectors, UINT32 minimumUpdateIntervalMs, BOOLEAN suppressUserConfirmation, XTaskQueueHandle queue, XPackageInstallationMonitorHandle *installationMonitor ) override
    {
        FIXME( "packageIdentifier %s, selectorCount %u stub!\n", str_or_null( packageIdentifier ), selectorCount );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XPackageInstallChunksAsync( const char *packageIdentifier, UINT32 selectorCount, XPackageChunkSelector *selectors, UINT32 minimumUpdateIntervalMs, BOOLEAN suppressUserConfirmation, XAsyncBlock *asyncBlock ) override
    {
        FIXME( "packageIdentifier %s, selectorCount %u, asyncBlock %p stub!\n", str_or_null( packageIdentifier ), selectorCount, asyncBlock );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XPackageInstallChunksResult( XAsyncBlock *asyncBlock, XPackageInstallationMonitorHandle *installationMonitor ) override
    {
        FIXME( "asyncBlock %p, installationMonitor %p stub!\n", asyncBlock, installationMonitor );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XPackageEstimateDownloadSize( const char *packageIdentifier, UINT32 selectorCount, XPackageChunkSelector *selectors, UINT64 *downloadSize, BOOLEAN *shouldPresentUserConfirmation ) override
    {
        FIXME( "packageIdentifier %s, selectorCount %u stub!\n", str_or_null( packageIdentifier ), selectorCount );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XPackageUninstallChunks( const char *packageIdentifier, UINT32 selectorCount, XPackageChunkSelector *selectors ) override
    {
        FIXME( "packageIdentifier %s, selectorCount %u stub!\n", str_or_null( packageIdentifier ), selectorCount );
        return E_NOTIMPL;
    }

    HRESULT WINAPI __PADDING__() override { FIXME( "stub!\n" ); return E_NOTIMPL; }
    HRESULT WINAPI __PADDING_2__() override { FIXME( "stub!\n" ); return E_NOTIMPL; }

    BOOLEAN WINAPI XPackageUnregisterPackageInstalled( XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        TRACE( "wait %d.\n", wait );
        return TRUE;
    }

    HRESULT WINAPI __PADDING_3__() override { FIXME( "stub!\n" ); return E_NOTIMPL; }

    HRESULT WINAPI XPackageGetMountPathSize( XPackageMountHandle mount, SIZE_T *pathSize ) override
    {
        FIXME( "mount %p, pathSize %p stub!\n", mount, pathSize );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XPackageGetMountPath( XPackageMountHandle mount, SIZE_T pathSize, char *path ) override
    {
        FIXME( "mount %p, pathSize %Iu, path %p stub!\n", mount, pathSize, path );
        return E_NOTIMPL;
    }

    void WINAPI XPackageCloseMountHandle( XPackageMountHandle mount ) override
    {
        FIXME( "mount %p stub!\n", mount );
    }

    HRESULT WINAPI __PADDING_4__() override { FIXME( "stub!\n" ); return E_NOTIMPL; }

    HRESULT WINAPI XPackageEnumeratePackages( XPackageKind kind, XPackageEnumerationScope scope, void *context, XPackageEnumerationCallback *callback ) override
    {
        return EnumeratePackages( kind, scope, context, callback );
    }

    HRESULT WINAPI XPackageRegisterPackageInstalled( XTaskQueueHandle queue, void *context, XPackageInstalledCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        return RegisterPackageInstalled( queue, context, callback, token );
    }

    HRESULT WINAPI XPackageGetWriteStats( XPackageWriteStats *writeStats ) override
    {
        FIXME( "writeStats %p stub!\n", writeStats );
        return E_NOTIMPL;
    }

    HRESULT WINAPI __PADDING_5__() override { FIXME( "stub!\n" ); return E_NOTIMPL; }

    HRESULT WINAPI XPackageUninstallUWPInstance( const char *packageName ) override
    {
        FIXME( "packageName %s stub!\n", str_or_null( packageName ) );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XPackageEnumerateFeatures( const char *packageIdentifier, void *context, XPackageFeatureEnumerationCallback *callback ) override
    {
        FIXME( "packageIdentifier %s, context %p, callback %p stub!\n", str_or_null( packageIdentifier ), context, callback );
        return E_NOTIMPL;
    }

    BOOLEAN WINAPI XPackageUninstallPackage( const char *packageIdentifier ) override
    {
        FIXME( "packageIdentifier %s stub!\n", str_or_null( packageIdentifier ) );
        return FALSE;
    }

    // ------------------------------------------------------------ IXPackageImpl2

    HRESULT WINAPI XPackageEnumeratePackages2( XPackageKind kind, XPackageEnumerationScope scope, void *context, XPackageEnumerationCallback *callback ) override
    {
        return EnumeratePackages( kind, scope, context, callback );
    }

    HRESULT WINAPI XPackageRegisterPackageInstalled2( XTaskQueueHandle queue, void *context, XPackageInstalledCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        return RegisterPackageInstalled( queue, context, callback, token );
    }

    HRESULT WINAPI XPackageMountWithUiAsync( const char *packageIdentifier, XAsyncBlock *async ) override
    {
        FIXME( "packageIdentifier %s, async %p stub!\n", str_or_null( packageIdentifier ), async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XPackageMountWithUiResult( XAsyncBlock *async, XPackageMountHandle *mount ) override
    {
        FIXME( "async %p, mount %p stub!\n", async, mount );
        return E_NOTIMPL;
    }

    // ------------------------------------------------------------ IXPackageImpl3

    HRESULT WINAPI XPackageEnumeratePackages3( XPackageKind kind, XPackageEnumerationScope scope, void *context, XPackageEnumerationCallback *callback ) override
    {
        return EnumeratePackages( kind, scope, context, callback );
    }

    HRESULT WINAPI XPackageRegisterPackageInstalled3( XTaskQueueHandle queue, void *context, XPackageInstalledCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        return RegisterPackageInstalled( queue, context, callback, token );
    }

    // ------------------------------------------------------------ IXPackageImpl4

    HRESULT WINAPI XPackageGetKind( const char *packageIdentifier, XPackageKind *kind ) override
    {
        TRACE( "packageIdentifier %s, kind %p.\n", str_or_null( packageIdentifier ), kind );
        if (!packageIdentifier || !kind) return E_INVALIDARG;

        char id[PackageIdentifierBytes];
        CurrentPackageIdentifier( id );
        if (strcmp( packageIdentifier, id ))
        {
            FIXME( "unknown package %s.\n", packageIdentifier );
            return E_NOTIMPL;
        }
        *kind = XPackageKind::Game;
        return S_OK;
    }

private:
    static HRESULT EnumeratePackages( XPackageKind kind, XPackageEnumerationScope scope, void *context, XPackageEnumerationCallback *callback )
    {
        FIXME( "kind %u, scope %u, context %p, callback %p stub!\n", static_cast<UINT32>(kind), static_cast<UINT32>(scope), context, callback );
        return E_NOTIMPL;
    }

    static HRESULT RegisterPackageInstalled( XTaskQueueHandle queue, void *context, XPackageInstalledCallback *callback, XTaskQueueRegistrationToken *token )
    {
        FIXME( "queue %p, context %p, callback %p, token %p stub!\n", queue, context, callback, token );
        return E_NOTIMPL;
    }

    std::atomic_long ref{ 1 };
};

static XPackageImpl g_x_package;

IXPackageImpl *x_package_impl = static_cast<IXPackageImpl *>(&g_x_package);

/*
 * Xbox Game runtime Library
 *  GDK Component: System API -> XSystem
 *
 * Copyright 2026 Olivia Ryan (C original), C++ port for xodus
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
#include <cstring>

static constexpr SIZE_T XSystemConsoleIdBytes = 39;
static constexpr SIZE_T XSystemXboxLiveSandboxIdMaxBytes = 16;

// Copies id (with its NUL) if it fits in the buffer. The used size is optional (_Out_opt_):
// several games pass NULL (xgameruntime#22 and #26), Strive among them.
static HRESULT copy_id( const char *id, SIZE_T minSize, INT32 size, char *buffer, SIZE_T *used )
{
    if (!buffer) return E_POINTER;
    if (size < 0 || static_cast<SIZE_T>(size) < minSize) return HRESULT_FROM_WIN32( ERROR_INSUFFICIENT_BUFFER );

    SIZE_T len = strlen( id ) + 1;
    memcpy( buffer, id, len );
    if (used) *used = len;
    return S_OK;
}

class XSystemImpl :
    public IXSystemImpl5
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXSystemImpl ) ||
             iid == __uuidof( IXSystemImpl2 ) ||
             iid == __uuidof( IXSystemImpl3 ) ||
             iid == __uuidof( IXSystemImpl4 ) ||
             iid == __uuidof( IXSystemImpl5 ) )
        {
            AddRef();
            *out = static_cast<IXSystemImpl5 *>(this);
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
        return curr;
    }

    HRESULT WINAPI XSystemGetConsoleId( INT32 consoleIdSize, LPSTR consoleId, SIZE_T *consoleIdUsed ) override
    {
        TRACE( "consoleIdSize %d, consoleId %p, consoleIdUsed %p.\n", consoleIdSize, consoleId, consoleIdUsed );
        // On PC the Console ID is always this one
        return copy_id( "00000000.00000000.00000000.00000000.00", XSystemConsoleIdBytes, consoleIdSize, consoleId, consoleIdUsed );
    }

    HRESULT WINAPI XSystemGetXboxLiveSandboxId( INT32 sandboxIdSize, LPSTR sandboxId, SIZE_T *sandboxIdUsed ) override
    {
        TRACE( "sandboxIdSize %d, sandboxId %p, sandboxIdUsed %p.\n", sandboxIdSize, sandboxId, sandboxIdUsed );
        return copy_id( "RETAIL", XSystemXboxLiveSandboxIdMaxBytes, sandboxIdSize, sandboxId, sandboxIdUsed );
    }

    HRESULT WINAPI XSystemGetAppSpecificDeviceId( INT32 appSpecificDeviceIdSize, LPSTR appSpecificDeviceId, SIZE_T *appSpecificDeviceIdUsed ) override
    {
        FIXME( "appSpecificDeviceIdSize %d, appSpecificDeviceId %p, appSpecificDeviceIdUsed %p stub!\n", appSpecificDeviceIdSize, appSpecificDeviceId, appSpecificDeviceIdUsed );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSystemHandleTrack( XSystemHandleCallback callback, void *context ) override
    {
        FIXME( "callback %p, context %p stub!\n", callback, context );
        return E_NOTIMPL;
    }

    BOOLEAN WINAPI XSystemIsHandleValid( XSystemHandle handle ) override
    {
        // No handle tracking: assumed valid
        FIXME( "handle %p stub!\n", handle );
        return TRUE;
    }

    void WINAPI XSystemAllowFullDownloadBandwidth( BOOLEAN enable ) override
    {
        FIXME( "enable %d stub!\n", enable );
    }

private:
    std::atomic_long ref{ 1 };
};

static XSystemImpl g_x_system;

IXSystemImpl *x_system_impl = static_cast<IXSystemImpl *>(&g_x_system);

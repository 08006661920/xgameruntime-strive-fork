/*
 * Xbox Game runtime Library
 *  GDK Component: System API -> XDisplay and XLauncher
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

class XDisplayImpl :
    public IXDisplayImpl
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXDisplayImpl ) )
        {
            AddRef();
            *out = static_cast<IXDisplayImpl *>(this);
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

    // ------------------------------------------------------------ IXDisplayImpl

    HRESULT WINAPI __PADDING__(  ) override
    {
        WARN( "padding function called! It's unknown what this function does.\n" );
        return E_NOTIMPL;
    }

    XDisplayHdrModeResult WINAPI XDisplayTryEnableHdrMode( XDisplayHdrModePreference displayModePreference, XDisplayHdrModeInfo *displayHdrModeInfo ) override
    {
        FIXME( "displayHdrModeInfo %p stub!\n", displayHdrModeInfo );
        return XDisplayHdrModeResult::Unknown;
    }

private:
    std::atomic_long ref{ 1 };
};

static XDisplayImpl g_x_display;

IXDisplayImpl *x_display_impl = static_cast<IXDisplayImpl *>(&g_x_display);

class XLauncherImpl :
    public IXLauncherImpl
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXLauncherImpl ) )
        {
            AddRef();
            *out = static_cast<IXLauncherImpl *>(this);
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

    // ------------------------------------------------------------ IXLauncherImpl

    HRESULT WINAPI XLaunchUri( XUserHandle user, const char *uri ) override
    {
        FIXME( "user %p, uri %p stub!\n", user, uri );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XDisplayAcquireTimeoutDeferral( XDisplayTimeoutDeferralHandle *handle ) override
    {
        FIXME( "handle %p stub!\n", handle );
        return E_NOTIMPL;
    }

    void WINAPI XDisplayCloseTimeoutDeferralHandle( XDisplayTimeoutDeferralHandle handle ) override
    {
        FIXME( "handle %p stub!\n", handle );
    }

private:
    std::atomic_long ref{ 1 };
};

static XLauncherImpl g_x_launcher;

IXLauncherImpl *x_launcher_impl = static_cast<IXLauncherImpl *>(&g_x_launcher);

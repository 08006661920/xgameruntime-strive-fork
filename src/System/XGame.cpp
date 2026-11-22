/*
 * Xbox Game runtime Library
 *  GDK Component: System API -> XGame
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
#include <cstdlib>

static const char *str_or_null( const char *s ) { return s ? s : "(null)"; }

class XGameImpl :
    public IXGameImpl3
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXGameImpl ) ||
             iid == __uuidof( IXGameImpl2 ) ||
             iid == __uuidof( IXGameImpl3 ) )
        {
            AddRef();
            *out = static_cast<IXGameImpl3 *>(this);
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

    HRESULT WINAPI XGameGetXboxTitleId( UINT32 *titleId ) override
    {
        // xodus exports the game's title id (hex, from MicrosoftGame.config) in XODUS_TITLE_ID
        char buf[32];

        if (!titleId) return E_POINTER;
        if (GetEnvironmentVariableA( "XODUS_TITLE_ID", buf, sizeof(buf) ))
        {
            *titleId = static_cast<UINT32>(strtoul( buf, nullptr, 16 ));
            TRACE( "titleId %#x (XODUS_TITLE_ID).\n", *titleId );
            return S_OK;
        }

        FIXME( "titleId %p stub!\n", titleId );
        return E_NOTIMPL;
    }

    void WINAPI XLaunchNewGame( LPCSTR exePath, LPCSTR args, XUserHandle defaultUser ) override
    {
        FIXME( "exePath %s, args %s, defaultUser %p stub!\n", str_or_null( exePath ), str_or_null( args ), defaultUser );
    }

    HRESULT WINAPI XLaunchRestartOnCrash( LPCSTR args, UINT32 reserved ) override
    {
        FIXME( "args %s, reserved %u stub!\n", str_or_null( args ), reserved );
        return E_NOTIMPL;
    }

private:
    std::atomic_long ref{ 1 };
};

static XGameImpl g_x_game;

IXGameImpl *x_game_impl = static_cast<IXGameImpl *>(&g_x_game);

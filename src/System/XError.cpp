/*
 * Xbox Game runtime Library
 *  GDK Component: System API -> XError
 *
 * C++ port of the C xgameruntime (Xodus fork), tested with Guilty Gear -Strive-.
 * The game registers an error callback and options; XErrorReport (exported from main.cpp) uses them.
 * In the C version these were stubs that stored nothing.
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

namespace
{
    std::atomic<XErrorCallback *> g_callback{ nullptr };
    std::atomic<void *> g_context{ nullptr };
    std::atomic<UINT32> g_options_debugger{ static_cast<UINT32>(XErrorOptions::None) };
    std::atomic<UINT32> g_options_no_debugger{ static_cast<UINT32>(XErrorOptions::None) };

    bool Has( UINT32 options, XErrorOptions flag ) { return options & static_cast<UINT32>(flag); }
}

// Called by XErrorReport: notifies the game's callback and applies the options.
HRESULT XErrorReportImpl( HRESULT status, LPCSTR message )
{
    const char *msg = message ? message : "";
    WARN( "hr %#lx: %s\n", static_cast<unsigned long>(status), msg );

    if (XErrorCallback *callback = g_callback.load()) callback( status, msg, g_context.load() );

    bool debugger = IsDebuggerPresent();
    UINT32 options = debugger ? g_options_debugger.load() : g_options_no_debugger.load();
    if (Has( options, XErrorOptions::OutputDebugStringOnError ))
    {
        OutputDebugStringA( msg );
        OutputDebugStringA( "\n" );
    }
    if (Has( options, XErrorOptions::DebugBreakOnError ) && debugger) DebugBreak();
    // FailFast is not applied: with APIs still incomplete we'd rather not kill the game.
    if (Has( options, XErrorOptions::FailFastOnError )) FIXME( "FailFastOnError ignored (hr %#lx)\n", static_cast<unsigned long>(status) );
    return status;
}

class XErrorImpl :
    public IXErrorImpl
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXErrorImpl ) )
        {
            AddRef();
            *out = static_cast<IXErrorImpl *>(this);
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

    // ------------------------------------------------------------ IXErrorImpl

    HRESULT WINAPI __PADDING__() override
    {
        WARN( "padding function called! It's unknown what this function does.\n" );
        return E_NOTIMPL;
    }

    void WINAPI XErrorSetCallback( XErrorCallback *callback, void *context ) override
    {
        TRACE( "callback %p, context %p.\n", callback, context );
        g_context = context;
        g_callback = callback;
    }

    void WINAPI XErrorSetOptions( XErrorOptions optionsDebuggerPresent, XErrorOptions optionsDebuggerNotPresent ) override
    {
        TRACE( "optionsDebuggerPresent %#x, optionsDebuggerNotPresent %#x.\n", static_cast<UINT32>(optionsDebuggerPresent), static_cast<UINT32>(optionsDebuggerNotPresent) );
        g_options_debugger = static_cast<UINT32>(optionsDebuggerPresent);
        g_options_no_debugger = static_cast<UINT32>(optionsDebuggerNotPresent);
    }

private:
    std::atomic_long ref{ 1 };
};

static XErrorImpl g_x_error;

IXErrorImpl *x_error_impl = static_cast<IXErrorImpl *>(&g_x_error);

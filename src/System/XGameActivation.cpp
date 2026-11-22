/*
 * Xbox Game runtime Library
 *  GDK Component: System API -> XGameActivation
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

class XGameActivationImpl :
    public IXGameActivationImpl
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXGameActivationImpl ) )
        {
            AddRef();
            *out = static_cast<IXGameActivationImpl *>(this);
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

    // ------------------------------------------------------------ IXGameActivationImpl

    HRESULT WINAPI XGameActivationRegisterForEvent( XTaskQueueHandle queue, void *context, XGameActivationCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        FIXME( "queue %p, context %p, callback %p, token %p stub!\n", queue, context, callback, token );
        return E_NOTIMPL;
    }

    BOOLEAN WINAPI XGameActivationUnregisterForEvent( XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        FIXME( "stub!\n" );
        return FALSE;
    }

    HRESULT WINAPI XGameActivationAcceptPendingInvite( const char *inviteUri ) override
    {
        FIXME( "inviteUri %p stub!\n", inviteUri );
        return E_NOTIMPL;
    }

private:
    std::atomic_long ref{ 1 };
};

static XGameActivationImpl g_x_game_activation;

IXGameActivationImpl *x_game_activation_impl = static_cast<IXGameActivationImpl *>(&g_x_game_activation);

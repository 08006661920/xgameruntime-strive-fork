/*
 * Xbox Game runtime Library
 *  GDK Component: System API -> XGameInvite
 *
 * C++ port of the C xgameruntime (Xodus fork), tested with Guilty Gear -Strive-.
 * Xbox invites arrive through the Xbox Live notification service, which Xodus doesn't have:
 * registrations are accepted (the game keeps listening) but no invite ever arrives.
 * In the C version registering returned E_NOTIMPL.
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

class XGameInviteImpl :
    public IXGameInviteImpl2
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXGameInviteImpl ) ||
             iid == __uuidof( IXGameInviteImpl2 ) )
        {
            AddRef();
            *out = static_cast<IXGameInviteImpl2 *>(this);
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

    // ------------------------------------------------------------ IXGameInviteImpl

    HRESULT WINAPI XGameInviteRegisterForEvent( XTaskQueueHandle queue, void *context, XGameInviteEventCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        TRACE( "queue %p, context %p, callback %p, token %p.\n", queue, context, callback, token );
        return Register( callback, token );
    }

    BOOLEAN WINAPI XGameInviteUnregisterForEvent( XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        TRACE( "token %llu, wait %d.\n", static_cast<unsigned long long>(token.token), wait );
        return TRUE;
    }

    // ------------------------------------------------------------ IXGameInviteImpl2

    HRESULT WINAPI XGameInviteRegisterForPendingEvent( XTaskQueueHandle queue, void *context, XGameInviteEventCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        TRACE( "queue %p, context %p, callback %p, token %p.\n", queue, context, callback, token );
        return Register( callback, token );
    }

    BOOLEAN WINAPI XGameInviteUnregisterForPendingEvent( XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        TRACE( "token %llu, wait %d.\n", static_cast<unsigned long long>(token.token), wait );
        return TRUE;
    }

    HRESULT WINAPI XGameInviteAcceptPendingInvite( const char *inviteUri ) override
    {
        FIXME( "inviteUri %s stub!\n", inviteUri ? inviteUri : "(null)" );
        return E_NOTIMPL;
    }

private:
    HRESULT Register( XGameInviteEventCallback *callback, XTaskQueueRegistrationToken *token )
    {
        if (!callback || !token) return E_INVALIDARG;
        token->token = ++next_token;
        return S_OK;
    }

    std::atomic<UINT64> next_token{ 0 };
    std::atomic_long ref{ 1 };
};

static XGameInviteImpl g_x_game_invite;

IXGameInviteImpl *x_game_invite_impl = static_cast<IXGameInviteImpl *>(&g_x_game_invite);

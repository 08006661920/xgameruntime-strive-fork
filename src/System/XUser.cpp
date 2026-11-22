/*
 * Xbox Game runtime Library
 *  GDK Component: System API -> XUser
 *
 * Copyright (C) 2026 Olivia Ryan
 * Implementation (Xodus fork, port of the C xgameruntime): a single user, with the account's real identity
 * and real XSTS tokens through xodus-service. Tested with Guilty Gear -Strive- (online).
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
#include "AsyncResult.h"
#include "XodusService.h"

#include <atomic>
#include <cstring>
#include <string>
#include <vector>

// Single user: the handle is this object's address.
struct XUser { int dummy; };
static XUser g_local_user;

static XUserHandle LocalUser() { return &g_local_user; }

static const char *str_or_null( const char *s ) { return s ? s : "(null)"; }

static const char AddIdentity[] = "XUserAddAsync";
static const char PrivilegeIdentity[] = "XUserResolvePrivilegeWithUiAsync";
static const char TokenIdentity[] = "XUserGetTokenAndSignatureAsync";
static const char TokenUtf16Identity[] = "XUserGetTokenAndSignatureUtf16Async";

// XSTS tokens: the async result stores offsets instead of pointers; *Result turns them into pointers
// into the game's buffer. tokenSize/signatureSize include the NUL. No signature: Strive's endpoints
// have no signature policy.
template <typename Data, typename Char>
static HRESULT BeginToken( XAsyncBlock *async, const char *identity, const char *url, bool force )
{
    std::string token;
    if (FAILED( XodusService::GetToken( url, force, token ) ))
    {
        WARN( "no token for %s.\n", url );
        return AsyncBeginWithResult( async, identity, identity, E_FAIL, nullptr, 0 );
    }

    std::vector<Char> text;
    if constexpr (sizeof(Char) == sizeof(char))
        text.assign( token.begin(), token.end() );
    else
    {
        int n = MultiByteToWideChar( CP_UTF8, 0, token.c_str(), -1, nullptr, 0 );
        text.resize( n > 0 ? n - 1 : 0 );
        if (n > 1) MultiByteToWideChar( CP_UTF8, 0, token.c_str(), -1, reinterpret_cast<WCHAR *>(text.data()), n );
    }
    SIZE_T count = text.size() + 1; // with NUL

    std::vector<UINT8> buf( sizeof(Data) + (count + 1) * sizeof(Char), 0 );
    auto *d = reinterpret_cast<Data *>(buf.data());
    auto *chars = reinterpret_cast<Char *>(buf.data() + sizeof(Data));
    if (!text.empty()) memcpy( chars, text.data(), text.size() * sizeof(Char) );

    if constexpr (sizeof(Char) == sizeof(char)) { d->tokenSize = count; d->signatureSize = 1; }
    else { d->tokenCount = count; d->signatureCount = 1; }
    d->token = reinterpret_cast<const Char *>(sizeof(Data));
    d->signature = reinterpret_cast<const Char *>(sizeof(Data) + count * sizeof(Char));

    return AsyncBeginWithResult( async, identity, identity, S_OK, buf.data(), buf.size() );
}

template <typename Data, typename Char>
static HRESULT TokenResult( XAsyncBlock *async, const char *identity, SIZE_T bufferSize, void *buffer, Data **ptrToBuffer, SIZE_T *bufferUsed )
{
    HRESULT hr = ::XAsyncGetResult( async, identity, bufferSize, buffer, bufferUsed );
    if (SUCCEEDED( hr ) && buffer)
    {
        auto *base = static_cast<UINT8 *>(buffer);
        auto *d = static_cast<Data *>(buffer);
        d->token = reinterpret_cast<const Char *>(base + reinterpret_cast<ULONG_PTR>(d->token));
        d->signature = reinterpret_cast<const Char *>(base + reinterpret_cast<ULONG_PTR>(d->signature));
        if (ptrToBuffer) *ptrToBuffer = d;
    }
    return hr;
}

static bool ForceRefresh( XUserGetTokenAndSignatureOptions options )
{
    return static_cast<UINT32>(options) & static_cast<UINT32>(XUserGetTokenAndSignatureOptions::ForceRefresh);
}

class XUserImpl :
    public IXUserImpl6, public IXUserGamertagImpl
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXUserImpl ) ||
             iid == __uuidof( IXUserImpl2 ) ||
             iid == __uuidof( IXUserImpl3 ) ||
             iid == __uuidof( IXUserImpl4 ) ||
             iid == __uuidof( IXUserImpl5 ) ||
             iid == __uuidof( IXUserImpl6 ) )
        {
            AddRef();
            *out = static_cast<IXUserImpl6 *>(this);
            return S_OK;
        }

        if ( iid == __uuidof( IXUserGamertagImpl ) )
        {
            AddRef();
            *out = static_cast<IXUserGamertagImpl *>(this);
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

    HRESULT WINAPI XUserDuplicateHandle( XUserHandle handle, XUserHandle *duplicatedHandle ) override
    {
        TRACE( "handle %p, duplicatedHandle %p.\n", handle, duplicatedHandle );
        if (!duplicatedHandle) return E_POINTER;
        *duplicatedHandle = handle;
        return S_OK;
    }

    void WINAPI XUserCloseHandle( XUserHandle user ) override
    {
        TRACE( "user %p.\n", user );
    }

    INT32 WINAPI XUserCompare( XUserHandle user1, XUserHandle user2 ) override
    {
        return user1 == user2 ? 0 : (user1 < user2 ? -1 : 1);
    }

    HRESULT WINAPI XUserGetMaxUsers( UINT32 *maxUsers ) override
    {
        TRACE( "maxUsers %p.\n", maxUsers );
        if (!maxUsers) return E_POINTER;
        *maxUsers = 1;
        return S_OK;
    }

    HRESULT WINAPI XUserAddAsync( XUserAddOptions options, XAsyncBlock *async ) override
    {
        XUserHandle h = LocalUser();
        TRACE( "options %#x -> local user %p.\n", static_cast<UINT32>(options), h );
        return AsyncBeginWithValue( async, AddIdentity, AddIdentity, h );
    }

    HRESULT WINAPI XUserAddResult( XAsyncBlock *async, XUserHandle *newUser ) override
    {
        TRACE( "async %p, newUser %p.\n", async, newUser );
        if (!newUser) return E_POINTER;
        return ::XAsyncGetResult( async, AddIdentity, sizeof(*newUser), newUser, nullptr );
    }

    HRESULT WINAPI XUserGetLocalId( XUserHandle user, XUserLocalId *userLocalId ) override
    {
        if (!userLocalId) return E_POINTER;
        userLocalId->value = 1;
        return S_OK;
    }

    HRESULT WINAPI XUserFindUserByLocalId( XUserLocalId userLocalId, XUserHandle *handle ) override
    {
        if (!handle) return E_POINTER;
        if (userLocalId.value != 1) return E_GAMEUSER_USER_NOT_FOUND;
        *handle = LocalUser();
        return S_OK;
    }

    HRESULT WINAPI XUserGetId( XUserHandle user, UINT64 *userId ) override
    {
        if (!userId) return E_POINTER;
        *userId = XodusService::GetIdentity().xuid;
        return S_OK;
    }

    HRESULT WINAPI XUserFindUserById( UINT64 userId, XUserHandle *handle ) override
    {
        if (!handle) return E_POINTER;
        if (userId != XodusService::GetIdentity().xuid) return E_GAMEUSER_USER_NOT_FOUND;
        *handle = LocalUser();
        return S_OK;
    }

    HRESULT WINAPI XUserGetIsGuest( XUserHandle user, BOOLEAN *isGuest ) override
    {
        if (!isGuest) return E_POINTER;
        *isGuest = FALSE;
        return S_OK;
    }

    HRESULT WINAPI XUserGetState( XUserHandle user, XUserState *state ) override
    {
        if (!state) return E_POINTER;
        *state = XUserState::SignedIn;
        return S_OK;
    }

    HRESULT WINAPI __PADDING__() override
    {
        WARN( "padding function called! It's unknown what this function does.\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserGetGamerPictureAsync( XUserHandle user, XUserGamerPictureSize pictureSize, XAsyncBlock *async ) override
    {
        FIXME( "user %p, pictureSize %u, async %p stub!\n", user, static_cast<UINT32>(pictureSize), async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserGetGamerPictureResultSize( XAsyncBlock *async, SIZE_T *bufferSize ) override
    {
        FIXME( "async %p, bufferSize %p stub!\n", async, bufferSize );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserGetGamerPictureResult( XAsyncBlock *async, SIZE_T bufferSize, void *buffer, SIZE_T *bufferUsed ) override
    {
        FIXME( "async %p, bufferSize %Iu, buffer %p, bufferUsed %p stub!\n", async, bufferSize, buffer, bufferUsed );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserGetAgeGroup( XUserHandle user, XUserAgeGroup *ageGroup ) override
    {
        if (!ageGroup) return E_POINTER;
        *ageGroup = XUserAgeGroup::Adult;
        return S_OK;
    }

    HRESULT WINAPI XUserCheckPrivilege( XUserHandle user, XUserPrivilegeOptions options, XUserPrivilege privilege, BOOLEAN *hasPrivilege, XUserPrivilegeDenyReason *reason ) override
    {
        TRACE( "privilege %u -> granted.\n", static_cast<UINT32>(privilege) );
        if (!hasPrivilege) return E_POINTER;
        *hasPrivilege = TRUE;
        if (reason) *reason = XUserPrivilegeDenyReason::None;
        return S_OK;
    }

    HRESULT WINAPI XUserResolvePrivilegeWithUiAsync( XUserHandle user, XUserPrivilegeOptions options, XUserPrivilege privilege, XAsyncBlock *async ) override
    {
        return AsyncBeginWithResult( async, PrivilegeIdentity, PrivilegeIdentity, S_OK, nullptr, 0 );
    }

    HRESULT WINAPI XUserResolvePrivilegeWithUiResult( XAsyncBlock *async ) override
    {
        return ::XAsyncGetResult( async, PrivilegeIdentity, 0, nullptr, nullptr );
    }

    HRESULT WINAPI XUserGetTokenAndSignatureAsync( XUserHandle user, XUserGetTokenAndSignatureOptions options, const char *method, const char *url, SIZE_T headerCount, const XUserGetTokenAndSignatureHttpHeader *headers, SIZE_T bodySize, const void *bodyBuffer, XAsyncBlock *async ) override
    {
        TRACE( "%s %s, options %#x.\n", str_or_null( method ), str_or_null( url ), static_cast<UINT32>(options) );
        if (!url || !async) return E_INVALIDARG;
        return BeginToken<XUserGetTokenAndSignatureData, char>( async, TokenIdentity, url, ForceRefresh( options ) );
    }

    HRESULT WINAPI XUserGetTokenAndSignatureResultSize( XAsyncBlock *async, SIZE_T *bufferSize ) override
    {
        return ::XAsyncGetResultSize( async, bufferSize );
    }

    HRESULT WINAPI XUserGetTokenAndSignatureResult( XAsyncBlock *async, SIZE_T bufferSize, void *buffer, XUserGetTokenAndSignatureData **ptrToBuffer, SIZE_T *bufferUsed ) override
    {
        return TokenResult<XUserGetTokenAndSignatureData, char>( async, TokenIdentity, bufferSize, buffer, ptrToBuffer, bufferUsed );
    }

    HRESULT WINAPI XUserGetTokenAndSignatureUtf16Async( XUserHandle user, XUserGetTokenAndSignatureOptions options, const WCHAR *method, const WCHAR *url, SIZE_T headerCount, const XUserGetTokenAndSignatureUtf16HttpHeader *headers, SIZE_T bodySize, const void *bodyBuffer, XAsyncBlock *async ) override
    {
        if (!url || !async) return E_INVALIDARG;
        char urla[2048];
        if (!WideCharToMultiByte( CP_UTF8, 0, url, -1, urla, sizeof(urla), nullptr, nullptr )) return E_INVALIDARG;
        TRACE( "%s, options %#x.\n", urla, static_cast<UINT32>(options) );
        return BeginToken<XUserGetTokenAndSignatureUtf16Data, WCHAR>( async, TokenUtf16Identity, urla, ForceRefresh( options ) );
    }

    HRESULT WINAPI XUserGetTokenAndSignatureUtf16ResultSize( XAsyncBlock *async, SIZE_T *bufferSize ) override
    {
        return ::XAsyncGetResultSize( async, bufferSize );
    }

    HRESULT WINAPI XUserGetTokenAndSignatureUtf16Result( XAsyncBlock *async, SIZE_T bufferSize, void *buffer, XUserGetTokenAndSignatureUtf16Data **ptrToBuffer, SIZE_T *bufferUsed ) override
    {
        return TokenResult<XUserGetTokenAndSignatureUtf16Data, WCHAR>( async, TokenUtf16Identity, bufferSize, buffer, ptrToBuffer, bufferUsed );
    }

    HRESULT WINAPI XUserResolveIssueWithUiAsync( XUserHandle user, const char *url, XAsyncBlock *async ) override
    {
        FIXME( "user %p, url %s, async %p stub!\n", user, str_or_null( url ), async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserResolveIssueWithUiResult( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserResolveIssueWithUiUtf16Async( XUserHandle user, const WCHAR *url, XAsyncBlock *async ) override
    {
        FIXME( "user %p, url %p, async %p stub!\n", user, url, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserResolveIssueWithUiUtf16Result( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserRegisterForChangeEvent( XTaskQueueHandle queue, void *context, XUserChangeEventCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        TRACE( "callback %p (no events).\n", callback );
        if (token) token->token = 1;
        return S_OK;
    }

    BOOLEAN WINAPI XUserUnregisterForChangeEvent( XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        return TRUE;
    }

    HRESULT WINAPI XUserGetSignOutDeferral( XUserSignOutDeferralHandle *deferral ) override
    {
        TRACE( "deferral %p.\n", deferral );
        if (deferral) *deferral = nullptr;
        return E_GAMEUSER_DEFERRAL_NOT_AVAILABLE;
    }

    void WINAPI XUserCloseSignOutDeferralHandle( XUserSignOutDeferralHandle deferral ) override
    {
        TRACE( "deferral %p.\n", deferral );
    }

    HRESULT WINAPI XUserAddByIdWithUiAsync( UINT64 userId, XAsyncBlock *async ) override
    {
        FIXME( "userId %llu, async %p stub!\n", static_cast<unsigned long long>(userId), async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserAddByIdWithUiResult( XAsyncBlock *async, XUserHandle *newUser ) override
    {
        FIXME( "async %p, newUser %p stub!\n", async, newUser );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserGetMsaTokenSilentlyAsync( XUserHandle user, XUserGetMsaTokenSilentlyOptions options, const char *scope, XAsyncBlock *async ) override
    {
        FIXME( "user %p, options %u, scope %s, async %p stub!\n", user, static_cast<UINT32>(options), str_or_null( scope ), async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserGetMsaTokenSilentlyResult( XAsyncBlock *async, SIZE_T resultTokenSize, char *resultToken, SIZE_T *resultTokenUsed ) override
    {
        FIXME( "async %p, resultTokenSize %Iu, resultToken %p, resultTokenUsed %p stub!\n", async, resultTokenSize, resultToken, resultTokenUsed );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserGetMsaTokenSilentlyResultSize( XAsyncBlock *async, SIZE_T *tokenSize ) override
    {
        FIXME( "async %p, tokenSize %p stub!\n", async, tokenSize );
        return E_NOTIMPL;
    }

    BOOLEAN WINAPI XUserIsStoreUser( XUserHandle user ) override
    {
        return TRUE;
    }

    HRESULT WINAPI XUserPlatformRemoteConnectSetEventHandlers( XTaskQueueHandle queue, XUserPlatformRemoteConnectEventHandlers *handlers ) override
    {
        FIXME( "queue %p, handlers %p stub!\n", queue, handlers );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserPlatformRemoteConnectCancelPrompt( XUserPlatformOperation operation ) override
    {
        FIXME( "operation %p stub!\n", operation );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserPlatformSpopPromptSetEventHandlers( XTaskQueueHandle queue, XUserPlatformSpopPromptEventHandler *handler, void *context ) override
    {
        FIXME( "queue %p, handler %p, context %p stub!\n", queue, handler, context );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserPlatformSpopPromptComplete( XUserPlatformOperation operation, XUserPlatformOperationResult result ) override
    {
        FIXME( "operation %p, result %u stub!\n", operation, static_cast<UINT32>(result) );
        return E_NOTIMPL;
    }

    BOOLEAN WINAPI XUserIsSignOutPresent() override
    {
        return FALSE;
    }

    HRESULT WINAPI XUserSignOutAsync( XUserHandle user, XAsyncBlock *async ) override
    {
        FIXME( "user %p, async %p stub!\n", user, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserSignOutResult( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    // ------------------------------------------------------------ IXUserGamertagImpl

    HRESULT WINAPI XUserGetGamertag( XUserHandle user, XUserGamertagComponent gamertagComponent, SIZE_T gamertagSize, char *gamertag, SIZE_T *gamertagUsed ) override
    {
        const std::string &name = XodusService::GetIdentity().gamertag;
        SIZE_T len = name.size() + 1;
        if (gamertagUsed) *gamertagUsed = len;
        if (!gamertag || gamertagSize < len) return E_NOT_SUFFICIENT_BUFFER;
        memcpy( gamertag, name.c_str(), len );
        return S_OK;
    }

private:
    std::atomic_long ref{ 1 };
};

class XUserDeviceImpl :
    public IXUserDeviceImpl2
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXUserDeviceImpl ) ||
             iid == __uuidof( IXUserDeviceImpl2 ) )
        {
            AddRef();
            *out = static_cast<IXUserDeviceImpl2 *>(this);
            return S_OK;
        }

        FIXME( "%s not implemented, returning E_NOINTERFACE.\n", debugstr_guid( &iid ) );
        return E_NOINTERFACE;
    }

    ULONG WINAPI AddRef() noexcept override { return static_cast<ULONG>(++ref); }
    ULONG WINAPI Release() noexcept override { return static_cast<ULONG>(--ref); }

    HRESULT WINAPI XUserFindForDevice( const APP_LOCAL_DEVICE_ID *deviceId, XUserHandle *handle ) override
    {
        // Every device belongs to the local user
        TRACE( "deviceId %p, handle %p.\n", deviceId, handle );
        if (!handle) return E_POINTER;
        *handle = LocalUser();
        return S_OK;
    }

    HRESULT WINAPI XUserRegisterForDeviceAssociationChanged( XTaskQueueHandle queue, void *context, XUserDeviceAssociationChangedCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        TRACE( "callback %p (no events).\n", callback );
        if (token) token->token = 2;
        return S_OK;
    }

    BOOLEAN WINAPI XUserUnregisterForDeviceAssociationChanged( XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        return TRUE;
    }

    HRESULT WINAPI XUserGetDefaultAudioEndpointUtf16( XUserLocalId user, XUserDefaultAudioEndpointKind defaultAudioEndpointKind, SIZE_T endpointIdUtf16Count, WCHAR *endpointIdUtf16, SIZE_T *endpointIdUtf16Used ) override
    {
        // Empty string = default audio device
        TRACE( "kind %u -> default device.\n", static_cast<UINT32>(defaultAudioEndpointKind) );
        if (!endpointIdUtf16 || !endpointIdUtf16Count) return E_NOT_SUFFICIENT_BUFFER;
        endpointIdUtf16[0] = 0;
        if (endpointIdUtf16Used) *endpointIdUtf16Used = 1;
        return S_OK;
    }

    HRESULT WINAPI XUserRegisterForDefaultAudioEndpointUtf16Changed( XTaskQueueHandle queue, void *context, XUserDefaultAudioEndpointUtf16ChangedCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        TRACE( "callback %p (no events).\n", callback );
        if (token) token->token = 3;
        return S_OK;
    }

    BOOLEAN WINAPI XUserUnregisterForDefaultAudioEndpointUtf16Changed( XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        return TRUE;
    }

    HRESULT WINAPI XUserFindControllerForUserWithUiAsync( XUserHandle user, XAsyncBlock *async ) override
    {
        FIXME( "user %p, async %p stub!\n", user, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XUserFindControllerForUserWithUiResult( XAsyncBlock *async, APP_LOCAL_DEVICE_ID *deviceId ) override
    {
        FIXME( "async %p, deviceId %p stub!\n", async, deviceId );
        return E_NOTIMPL;
    }

private:
    std::atomic_long ref{ 1 };
};

static XUserImpl g_x_user;
static XUserDeviceImpl g_x_user_device;

IXUserImpl *x_user_impl = static_cast<IXUserImpl *>(&g_x_user);
IXUserDeviceImpl *x_user_device_impl = static_cast<IXUserDeviceImpl *>(&g_x_user_device);

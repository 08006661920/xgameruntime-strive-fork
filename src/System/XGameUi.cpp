/*
 * Xbox Game runtime Library
 *  GDK Component: System API -> XGameUI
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

class XGameUiImpl :
    public IXGameUiImpl4
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXGameUiImpl ) ||
             iid == __uuidof( IXGameUiImpl2 ) ||
             iid == __uuidof( IXGameUiImpl3 ) ||
             iid == __uuidof( IXGameUiImpl4 ) )
        {
            AddRef();
            *out = static_cast<IXGameUiImpl4 *>(this);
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

    // ------------------------------------------------------------ IXGameUiImpl

    HRESULT WINAPI XGameUiShowMessageDialogAsync( XAsyncBlock *async, const char *titleText, const char *contentText, const char *firstButtonText, const char *secondButtonText, const char *thirdButtonText, XGameUiMessageDialogButton defaultButton, XGameUiMessageDialogButton cancelButton ) override
    {
        FIXME( "async %p, titleText %p, contentText %p, firstButtonText %p, secondButtonText %p, thirdButtonText %p stub!\n", async, titleText, contentText, firstButtonText, secondButtonText, thirdButtonText );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowMessageDialogResult( XAsyncBlock *async, XGameUiMessageDialogButton *resultButton ) override
    {
        FIXME( "async %p, resultButton %p stub!\n", async, resultButton );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowSendGameInviteAsync( XAsyncBlock *async, XUserHandle requestingUser, const char *sessionConfigurationId, const char *sessionTemplateName, const char *sessionId, const char *invitationText, const char *customActivationContext ) override
    {
        FIXME( "async %p, requestingUser %p, sessionConfigurationId %p, sessionTemplateName %p, sessionId %p, invitationText %p, customActivationContext %p stub!\n", async, requestingUser, sessionConfigurationId, sessionTemplateName, sessionId, invitationText, customActivationContext );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowSendGameInviteResult( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowPlayerProfileCardAsync( XAsyncBlock *async, XUserHandle requestingUser, UINT64 targetPlayer ) override
    {
        FIXME( "async %p, requestingUser %p stub!\n", async, requestingUser );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowPlayerProfileCardResult( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowAchievementsAsync( XAsyncBlock *async, XUserHandle requestingUser, UINT32 titleId ) override
    {
        FIXME( "async %p, requestingUser %p stub!\n", async, requestingUser );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowAchievementsResult( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowPlayerPickerAsync( XAsyncBlock *async, XUserHandle requestingUser, const char *promptText, UINT32 selectFromPlayersCount, const UINT64 *selectFromPlayers, UINT32 preSelectedPlayersCount, UINT64 *preSelectedPlayers, UINT32 minSelectionCount, UINT32 maxSelectionCount ) override
    {
        FIXME( "async %p, requestingUser %p, promptText %p, selectFromPlayers %p, preSelectedPlayers %p stub!\n", async, requestingUser, promptText, selectFromPlayers, preSelectedPlayers );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowPlayerPickerResultCount( XAsyncBlock *async, UINT32 *resultPlayersCount ) override
    {
        FIXME( "async %p, resultPlayersCount %p stub!\n", async, resultPlayersCount );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowPlayerPickerResult( XAsyncBlock *async, UINT32 resultPlayersCount, UINT64 *resultPlayers, UINT32 *resultPlayersUsed ) override
    {
        FIXME( "async %p, resultPlayers %p, resultPlayersUsed %p stub!\n", async, resultPlayers, resultPlayersUsed );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowErrorDialogAsync( XAsyncBlock *async, HRESULT errorCode, const char *context ) override
    {
        FIXME( "async %p, context %p stub!\n", async, context );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowErrorDialogResult( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiSetNotificationPositionHint( XGameUiNotificationPositionHint position ) override
    {
        FIXME( "stub!\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowTextEntryAsync( XAsyncBlock *async, const char *titleText, const char *descriptionText, const char *defaultText, XGameUiTextEntryInputScope inputScope, UINT32 maxTextLength ) override
    {
        FIXME( "async %p, titleText %p, descriptionText %p, defaultText %p stub!\n", async, titleText, descriptionText, defaultText );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowTextEntryResultSize( XAsyncBlock *async, UINT32 *resultTextBufferSize ) override
    {
        FIXME( "async %p, resultTextBufferSize %p stub!\n", async, resultTextBufferSize );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowTextEntryResult( XAsyncBlock *async, UINT32 resultTextBufferSize, char *resultTextBuffer, UINT32 *resultTextBufferUsed ) override
    {
        FIXME( "async %p, resultTextBuffer %p, resultTextBufferUsed %p stub!\n", async, resultTextBuffer, resultTextBufferUsed );
        return E_NOTIMPL;
    }

    HRESULT WINAPI __PADDING__(  ) override
    {
        WARN( "padding function called! It's unknown what this function does.\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI __PADDING_2__(  ) override
    {
        WARN( "padding function called! It's unknown what this function does.\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI __PADDING_3__(  ) override
    {
        WARN( "padding function called! It's unknown what this function does.\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI __PADDING_4__(  ) override
    {
        WARN( "padding function called! It's unknown what this function does.\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowWebAuthenticationAsync( XAsyncBlock *async, XUserHandle requestingUser, const char *requestUri, const char *completionUri ) override
    {
        FIXME( "async %p, requestingUser %p, requestUri %p, completionUri %p stub!\n", async, requestingUser, requestUri, completionUri );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowWebAuthenticationResultSize( XAsyncBlock *async, SIZE_T *bufferSize ) override
    {
        FIXME( "async %p, bufferSize %p stub!\n", async, bufferSize );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowWebAuthenticationResult( XAsyncBlock *async, SIZE_T bufferSize, void *buffer, XGameUiWebAuthenticationResultData **ptrToBuffer, SIZE_T *bufferUsed ) override
    {
        FIXME( "async %p, buffer %p, ptrToBuffer %p, bufferUsed %p stub!\n", async, buffer, ptrToBuffer, bufferUsed );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowWebAuthenticationWithOptionsAsync( XAsyncBlock *async, XUserHandle requestingUser, const char *requestUri, const char *completionUri, XGameUiWebAuthenticationOptions options ) override
    {
        FIXME( "async %p, requestingUser %p, requestUri %p, completionUri %p stub!\n", async, requestingUser, requestUri, completionUri );
        return E_NOTIMPL;
    }

    HRESULT WINAPI __PADDING_5__(  ) override
    {
        WARN( "padding function called! It's unknown what this function does.\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI __PADDING_6__(  ) override
    {
        WARN( "padding function called! It's unknown what this function does.\n" );
        return E_NOTIMPL;
    }


    // ------------------------------------------------------------ IXGameUiImpl2

    HRESULT WINAPI XGameUiShowMultiplayerActivityGameInviteAsync( XAsyncBlock *async, XUserHandle requestingUser ) override
    {
        FIXME( "async %p, requestingUser %p stub!\n", async, requestingUser );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowMultiplayerActivityGameInviteResult( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI __PADDING_7__(  ) override
    {
        WARN( "padding function called! It's unknown what this function does.\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI __PADDING_8__(  ) override
    {
        WARN( "padding function called! It's unknown what this function does.\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiTextEntryOpen( const XGameUiTextEntryOptions *options, UINT32 maxLength, const char *initialText, UINT32 initialCursorIndex, XGameUiTextEntryHandle *handle ) override
    {
        FIXME( "options %p, initialText %p, handle %p stub!\n", options, initialText, handle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiTextEntryClose( XGameUiTextEntryHandle handle ) override
    {
        FIXME( "handle %p stub!\n", handle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiTextEntryGetState( XGameUiTextEntryHandle handle, XGameUiTextEntryChangeTypeFlags *changeType, UINT32 *cursorIndex, UINT32 *imeClauseStartIndex, UINT32 *imeClauseEndIndex, UINT32 bufferSize, char *buffer ) override
    {
        FIXME( "handle %p, changeType %p, cursorIndex %p, imeClauseStartIndex %p, imeClauseEndIndex %p, buffer %p stub!\n", handle, changeType, cursorIndex, imeClauseStartIndex, imeClauseEndIndex, buffer );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiTextEntryGetExtents( XGameUiTextEntryHandle handle, XGameUiTextEntryExtents *extents ) override
    {
        FIXME( "handle %p, extents %p stub!\n", handle, extents );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiTextEntryUpdatePositionHint( XGameUiTextEntryHandle handle, XGameUiTextEntryPositionHint positionHint ) override
    {
        FIXME( "handle %p stub!\n", handle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiTextEntryUpdateVisibility( XGameUiTextEntryHandle handle, XGameUiTextEntryVisibilityFlags visibilityFlags ) override
    {
        FIXME( "handle %p stub!\n", handle );
        return E_NOTIMPL;
    }


    // ------------------------------------------------------------ IXGameUiImpl3

    HRESULT WINAPI XGameUiShowStateShareAsync( XAsyncBlock *async, XUserHandle requestingUser, const char *linkToken ) override
    {
        FIXME( "async %p, requestingUser %p, linkToken %p stub!\n", async, requestingUser, linkToken );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiShowStateShareResult( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }


    // ------------------------------------------------------------ IXGameUiImpl4

    HRESULT WINAPI XGameUiSetUiCallbacks( const XGameUiUiCallbacks *callbacks, BOOLEAN useSystemUiIfAvailable ) override
    {
        FIXME( "callbacks %p stub!\n", callbacks );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiSetMessageDialogUiResponse( XGameUiCallbackHandle callbackHandle, XGameUiMessageDialogButton response ) override
    {
        FIXME( "callbackHandle %p stub!\n", callbackHandle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiSetPlayerPickerUiResponse( XGameUiCallbackHandle callbackHandle, UINT32 playerCount, const UINT64 *players ) override
    {
        FIXME( "callbackHandle %p, players %p stub!\n", callbackHandle, players );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiSetTextEntryUiResponse( XGameUiCallbackHandle callbackHandle, const char *response ) override
    {
        FIXME( "callbackHandle %p, response %p stub!\n", callbackHandle, response );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiSetPlayerProfileCardUiResponse( XGameUiCallbackHandle callbackHandle ) override
    {
        FIXME( "callbackHandle %p stub!\n", callbackHandle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiSetSendGameInviteUiResponse( XGameUiCallbackHandle callbackHandle ) override
    {
        FIXME( "callbackHandle %p stub!\n", callbackHandle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiSetAchievementsUiResponse( XGameUiCallbackHandle callbackHandle ) override
    {
        FIXME( "callbackHandle %p stub!\n", callbackHandle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiSetMultiplayerActivityGameInviteUiResponse( XGameUiCallbackHandle callbackHandle ) override
    {
        FIXME( "callbackHandle %p stub!\n", callbackHandle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameUiSetErrorDialogUiResponse( XGameUiCallbackHandle callbackHandle ) override
    {
        FIXME( "callbackHandle %p stub!\n", callbackHandle );
        return E_NOTIMPL;
    }

private:
    std::atomic_long ref{ 1 };
};

static XGameUiImpl g_x_game_ui;

IXGameUiImpl4 *x_game_ui_impl = static_cast<IXGameUiImpl4 *>(&g_x_game_ui);

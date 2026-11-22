/*
 * Xbox Game runtime Library
 *  "Already resolved" async: the result is computed before XAsyncBegin and delivered by the provider.
 *  C++ port of xodus_async_start / xodus_async_result from the C xgameruntime (Xodus fork).
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 */

#ifndef __XGAMERUNTIME_ASYNCRESULT_H__
#define __XGAMERUNTIME_ASYNCRESULT_H__

#include "../private.h"

#include <functional>

// Starts an async that completes right away with `result` and a copy of data[0..size).
HRESULT AsyncBeginWithResult( XAsyncBlock *asyncBlock, const void *identity, const char *identityName,
                              HRESULT result, const void *data, SIZE_T size );

// "Already resolved" async whose `size`-byte result is written with `write( buffer, bufferSize )`
// when requested (for results with pointers into the game's buffer, like XGameSaveReadBlobData).
HRESULT AsyncBeginWithWriter( XAsyncBlock *asyncBlock, const void *identity, const char *identityName,
                              HRESULT result, SIZE_T size, std::function<void( void *, SIZE_T )> write );

// Same, for a trivially copyable value.
template <typename T>
HRESULT AsyncBeginWithValue( XAsyncBlock *asyncBlock, const void *identity, const char *identityName, const T &value )
{
    return AsyncBeginWithResult( asyncBlock, identity, identityName, S_OK, &value, sizeof(T) );
}

// Posts callback(context, canceled) to the completion queue, with a delay in ms.
HRESULT QueueCompletionCallback( XTaskQueueHandle queue, UINT32 delayMs, void *context, XTaskQueueCallback *callback );

#endif

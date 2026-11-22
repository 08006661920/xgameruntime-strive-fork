/*
 * Xbox Game runtime Library
 *  "Already resolved" async (see AsyncResult.h).
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 */

#include "AsyncResult.h"

#include <cstring>
#include <new>
#include <vector>

namespace
{
    struct Payload
    {
        HRESULT result;
        std::vector<UINT8> data;
        SIZE_T size = 0;                              // with write: number of bytes it will write
        std::function<void( void *, SIZE_T )> write;  // empty: data is copied
    };

    SIZE_T ResultSize( const Payload *p ) { return p->write ? p->size : p->data.size(); }

    HRESULT __stdcall Provider( XAsyncOp op, const XAsyncProviderData *d )
    {
        auto *p = static_cast<Payload *>(d->context);
        switch (op)
        {
        case XAsyncOp::Begin:
            return ::XAsyncSchedule( d->async, 0 );
        case XAsyncOp::DoWork:
            ::XAsyncComplete( d->async, p->result, SUCCEEDED( p->result ) ? ResultSize( p ) : 0 );
            return S_OK;
        case XAsyncOp::GetResult:
            if (p->write) p->write( d->buffer, d->bufferSize );
            else if (!p->data.empty()) memcpy( d->buffer, p->data.data(), std::min( p->data.size(), d->bufferSize ) );
            return S_OK;
        case XAsyncOp::Cleanup:
            delete p;
            return S_OK;
        default:
            return S_OK;
        }
    }
}

HRESULT AsyncBeginWithResult( XAsyncBlock *asyncBlock, const void *identity, const char *identityName,
                              HRESULT result, const void *data, SIZE_T size )
{
    if (!asyncBlock) return E_INVALIDARG;

    auto *p = new (std::nothrow) Payload{ result, {} };
    if (!p) return E_OUTOFMEMORY;
    if (size)
    {
        auto bytes = static_cast<const UINT8 *>(data);
        p->data.assign( bytes, bytes + size );
    }

    HRESULT hr = ::XAsyncBegin( asyncBlock, p, identity, identityName, Provider );
    if (FAILED( hr )) delete p;
    return hr;
}

HRESULT AsyncBeginWithWriter( XAsyncBlock *asyncBlock, const void *identity, const char *identityName,
                              HRESULT result, SIZE_T size, std::function<void( void *, SIZE_T )> write )
{
    if (!asyncBlock) return E_INVALIDARG;

    auto *p = new (std::nothrow) Payload{ result, {}, size, std::move( write ) };
    if (!p) return E_OUTOFMEMORY;

    HRESULT hr = ::XAsyncBegin( asyncBlock, p, identity, identityName, Provider );
    if (FAILED( hr )) delete p;
    return hr;
}

HRESULT QueueCompletionCallback( XTaskQueueHandle queue, UINT32 delayMs, void *context, XTaskQueueCallback *callback )
{
    return ::XTaskQueueSubmitDelayedCallback( queue, XTaskQueuePort::Completion, delayMs, context, callback );
}

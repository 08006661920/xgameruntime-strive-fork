/*
 * Xbox Game runtime Library
 *  GDK Component: System API -> XStore
 *
 * C++ port of the C xgameruntime (Xodus fork), tested with Guilty Gear -Strive-.
 * No real store: the base game has an active license (Xodus already validated it when decrypting the package)
 * and no add-ons or DLC are owned. The rest (product queries, purchases, UI) are stubs.
 * The stubs were generated from include/xstore.idl.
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

#include "AsyncResult.h"

#include <atomic>
#include <cstring>

// Dummy handles: they keep no state.
static int g_store_context;
static int g_durables_license;

class XStoreImpl :
    public IXStoreImpl6
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXStoreImpl ) ||
             iid == __uuidof( IXStoreImpl2 ) ||
             iid == __uuidof( IXStoreImpl3 ) ||
             iid == __uuidof( IXStoreImpl4 ) ||
             iid == __uuidof( IXStoreImpl5 ) ||
             iid == __uuidof( IXStoreImpl6 ) )
        {
            AddRef();
            *out = static_cast<IXStoreImpl6 *>(this);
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

    // ------------------------------------------------------------ implemented

    HRESULT WINAPI XStoreCreateContext( const XUserHandle user, XStoreContextHandle *storeContextHandle ) override
    {
        TRACE( "user %p, storeContextHandle %p.\n", user, storeContextHandle );
        if (!storeContextHandle) return E_POINTER;
        *storeContextHandle = reinterpret_cast<XStoreContextHandle>(&g_store_context);
        return S_OK;
    }

    void WINAPI XStoreCloseContextHandle( XStoreContextHandle storeContextHandle ) override
    {
        TRACE( "storeContextHandle %p.\n", storeContextHandle );
    }

    // Base game: active license. The SKU comes from XODUS_SKU_STORE_ID (Strive: 9MZDL6L34KF20010).
    HRESULT WINAPI XStoreQueryGameLicenseAsync( const XStoreContextHandle storeContextHandle, XAsyncBlock *async ) override
    {
        TRACE( "storeContextHandle %p, async %p.\n", storeContextHandle, async );
        XStoreGameLicense license{};
        GetEnvironmentVariableA( "XODUS_SKU_STORE_ID", license.skuStoreId, sizeof(license.skuStoreId) );
        license.isActive = TRUE;
        FIXME( "base game: active license (validated by Xodus when decrypting), sku %s\n", license.skuStoreId );
        return AsyncBeginWithValue( async, GameLicenseIdentity, "XStoreQueryGameLicenseAsync", license );
    }

    HRESULT WINAPI XStoreQueryGameLicenseResult( XAsyncBlock *async, XStoreGameLicense *license ) override
    {
        TRACE( "async %p, license %p.\n", async, license );
        if (!license) return E_POINTER;
        return ::XAsyncGetResult( async, GameLicenseIdentity, sizeof(*license), license, nullptr );
    }

    // Add-ons: none.
    HRESULT WINAPI XStoreQueryAddOnLicensesAsync( const XStoreContextHandle storeContextHandle, XAsyncBlock *async ) override
    {
        TRACE( "storeContextHandle %p, async %p.\n", storeContextHandle, async );
        return AsyncBeginWithResult( async, AddOnIdentity, "XStoreQueryAddOnLicensesAsync", S_OK, nullptr, 0 );
    }

    HRESULT WINAPI XStoreQueryAddOnLicensesResultCount( XAsyncBlock *async, UINT32 *count ) override
    {
        TRACE( "async %p, count %p.\n", async, count );
        if (!count) return E_POINTER;
        *count = 0;
        return ::XAsyncGetResult( async, AddOnIdentity, 0, nullptr, nullptr );
    }

    HRESULT WINAPI XStoreQueryAddOnLicensesResult( XAsyncBlock *async, UINT32 count, XStoreAddonLicense *addOnLicenses ) override
    {
        TRACE( "async %p, count %u, addOnLicenses %p.\n", async, count, addOnLicenses );
        return S_OK;
    }

    // DLC: no purchase lookup, a license that is never valid is returned (= not owned).
    HRESULT WINAPI XStoreAcquireLicenseForDurablesAsync( const XStoreContextHandle storeContextHandle, const char *storeId, XAsyncBlock *async ) override
    {
        TRACE( "storeContextHandle %p, storeId %s, async %p.\n", storeContextHandle, storeId ? storeId : "(null)", async );
        auto license = reinterpret_cast<XStoreLicenseHandle>(&g_durables_license);
        return AsyncBeginWithValue( async, DurablesIdentity, "XStoreAcquireLicenseForDurablesAsync", license );
    }

    HRESULT WINAPI XStoreAcquireLicenseForDurablesResult( XAsyncBlock *async, XStoreLicenseHandle *storeLicenseHandle ) override
    {
        TRACE( "async %p, storeLicenseHandle %p.\n", async, storeLicenseHandle );
        if (!storeLicenseHandle) return E_POINTER;
        return ::XAsyncGetResult( async, DurablesIdentity, sizeof(*storeLicenseHandle), storeLicenseHandle, nullptr );
    }

    BOOLEAN WINAPI XStoreIsLicenseValid( const XStoreLicenseHandle storeLicenseHandle ) override
    {
        TRACE( "storeLicenseHandle %p.\n", storeLicenseHandle );
        return FALSE;
    }

    void WINAPI XStoreCloseLicenseHandle( XStoreLicenseHandle storeLicenseHandle ) override
    {
        TRACE( "storeLicenseHandle %p.\n", storeLicenseHandle );
    }

    BOOLEAN WINAPI XStoreIsAvailabilityPurchasable( const XStoreAvailability availability ) override
    {
        TRACE( "availability %p.\n", &availability );
        return FALSE;
    }

    // Licenses never change: registration is accepted and the callback is never called.
    HRESULT WINAPI XStoreRegisterGameLicenseChanged( XStoreContextHandle storeContextHandle, XTaskQueueHandle queue, void *context, XStoreGameLicenseChangedCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        TRACE( "storeContextHandle %p, queue %p, context %p, callback %p, token %p.\n", storeContextHandle, queue, context, callback, token );
        if (token) token->token = 2;
        return S_OK;
    }

    BOOLEAN WINAPI XStoreUnregisterGameLicenseChanged( XStoreContextHandle storeContextHandle, XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        TRACE( "storeContextHandle %p, token %llu, wait %d.\n", storeContextHandle, static_cast<unsigned long long>(token.token), wait );
        return TRUE;
    }

    HRESULT WINAPI XStoreRegisterPackageLicenseLost( XStoreLicenseHandle licenseHandle, XTaskQueueHandle queue, void *context, XStorePackageLicenseLostCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        TRACE( "licenseHandle %p, queue %p, context %p, callback %p, token %p.\n", licenseHandle, queue, context, callback, token );
        if (token) token->token = 3;
        return S_OK;
    }

    BOOLEAN WINAPI XStoreUnregisterPackageLicenseLost( XStoreLicenseHandle licenseHandle, XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        TRACE( "licenseHandle %p, token %llu, wait %d.\n", licenseHandle, static_cast<unsigned long long>(token.token), wait );
        return TRUE;
    }

    // ------------------------------------------------------------ stubs (generated from the IDL)

    // ------------------------------------------------------------ IXStoreImpl
    HRESULT WINAPI XStoreQueryAssociatedProductsAsync( const XStoreContextHandle storeContextHandle, XStoreProductKind productKinds, UINT32 maxItemsToRetrievePerPage, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, async %p stub!\n", storeContextHandle, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryAssociatedProductsResult( XAsyncBlock *async, XStoreProductQueryHandle *productQueryHandle ) override
    {
        FIXME( "async %p, productQueryHandle %p stub!\n", async, productQueryHandle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryProductsAsync( const XStoreContextHandle storeContextHandle, XStoreProductKind productKinds, const char **storeIds, SIZE_T storeIdsCount, const char **actionFilters, SIZE_T actionFiltersCount, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, storeIds %p, actionFilters %p, async %p stub!\n", storeContextHandle, storeIds, actionFilters, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryProductsResult( XAsyncBlock *async, XStoreProductQueryHandle *productQueryHandle ) override
    {
        FIXME( "async %p, productQueryHandle %p stub!\n", async, productQueryHandle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryEntitledProductsAsync( const XStoreContextHandle storeContextHandle, XStoreProductKind productKinds, UINT32 maxItemsToRetrievePerPage, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, async %p stub!\n", storeContextHandle, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryEntitledProductsResult( XAsyncBlock *async, XStoreProductQueryHandle *productQueryHandle ) override
    {
        FIXME( "async %p, productQueryHandle %p stub!\n", async, productQueryHandle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryProductForCurrentGameAsync( const XStoreContextHandle storeContextHandle, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, async %p stub!\n", storeContextHandle, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryProductForCurrentGameResult( XAsyncBlock *async, XStoreProductQueryHandle *productQueryHandle ) override
    {
        FIXME( "async %p, productQueryHandle %p stub!\n", async, productQueryHandle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryProductForPackageAsync( const XStoreContextHandle storeContextHandle, XStoreProductKind productKinds, const char *packageIdentifier, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, packageIdentifier %p, async %p stub!\n", storeContextHandle, packageIdentifier, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryProductForPackageResult( XAsyncBlock *async, XStoreProductQueryHandle *productQueryHandle ) override
    {
        FIXME( "async %p, productQueryHandle %p stub!\n", async, productQueryHandle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreEnumerateProductsQuery( const XStoreProductQueryHandle productQueryHandle, void *context, XStoreProductQueryCallback *callback ) override
    {
        FIXME( "productQueryHandle %p, context %p, callback %p stub!\n", productQueryHandle, context, callback );
        return E_NOTIMPL;
    }

    BOOLEAN WINAPI XStoreProductsQueryHasMorePages( const XStoreProductQueryHandle productQueryHandle ) override
    {
        FIXME( "productQueryHandle %p stub!\n", productQueryHandle );
        return FALSE;
    }

    HRESULT WINAPI XStoreProductsQueryNextPageAsync( const XStoreProductQueryHandle productQueryHandle, XAsyncBlock *async ) override
    {
        FIXME( "productQueryHandle %p, async %p stub!\n", productQueryHandle, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreProductsQueryNextPageResult( XAsyncBlock *async, XStoreProductQueryHandle *productQueryHandle ) override
    {
        FIXME( "async %p, productQueryHandle %p stub!\n", async, productQueryHandle );
        return E_NOTIMPL;
    }

    void WINAPI XStoreCloseProductsQueryHandle( XStoreProductQueryHandle productQueryHandle ) override
    {
        FIXME( "productQueryHandle %p stub!\n", productQueryHandle );
    }

    HRESULT WINAPI XStoreAcquireLicenseForPackageAsync( const XStoreProductQueryHandle productQueryHandle, const char *packageIdentifier, XAsyncBlock *async ) override
    {
        FIXME( "productQueryHandle %p, packageIdentifier %p, async %p stub!\n", productQueryHandle, packageIdentifier, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreAcquireLicenseForPackageResult( XAsyncBlock *async, XStoreLicenseHandle *storeLicenseHandle ) override
    {
        FIXME( "async %p, storeLicenseHandle %p stub!\n", async, storeLicenseHandle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreCanAcquireLicenseForStoreIdAsync( const XStoreContextHandle storeContextHandle, const char *storeProductId, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, storeProductId %p, async %p stub!\n", storeContextHandle, storeProductId, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreCanAcquireLicenseForStoreIdResult( XAsyncBlock *async, XStoreCanAcquireLicenseResult *storeCanAcquireLicense ) override
    {
        FIXME( "async %p, storeCanAcquireLicense %p stub!\n", async, storeCanAcquireLicense );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreCanAcquireLicenseForPackageAsync( const XStoreContextHandle storeContextHandle, const char *packageIdentifier, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, packageIdentifier %p, async %p stub!\n", storeContextHandle, packageIdentifier, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreCanAcquireLicenseForPackageResult( XAsyncBlock *async, XStoreCanAcquireLicenseResult *storeCanAcquireLicense ) override
    {
        FIXME( "async %p, storeCanAcquireLicense %p stub!\n", async, storeCanAcquireLicense );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryConsumableBalanceRemainingAsync( const XStoreContextHandle storeContextHandle, const char *storeProductId, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, storeProductId %p, async %p stub!\n", storeContextHandle, storeProductId, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryConsumableBalanceRemainingResult( XAsyncBlock *async, XStoreConsumableResult *consumableResult ) override
    {
        FIXME( "async %p, consumableResult %p stub!\n", async, consumableResult );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreReportConsumableFulfillmentAsync( const XStoreContextHandle storeContextHandle, const char *storeProductId, UINT32 quantity, GUID trackingId, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, storeProductId %p, async %p stub!\n", storeContextHandle, storeProductId, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreReportConsumableFulfillmentResult( XAsyncBlock *async, XStoreConsumableResult *consumableResult ) override
    {
        FIXME( "async %p, consumableResult %p stub!\n", async, consumableResult );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreGetUserCollectionsIdAsync( const XStoreContextHandle storeContextHandle, const char *serviceTicket, const char *publisherUserId, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, serviceTicket %p, publisherUserId %p, async %p stub!\n", storeContextHandle, serviceTicket, publisherUserId, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreGetUserCollectionsIdResultSize( XAsyncBlock *async, SIZE_T *size ) override
    {
        FIXME( "async %p, size %p stub!\n", async, size );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreGetUserCollectionsIdResult( XAsyncBlock *async, SIZE_T size, char *result ) override
    {
        FIXME( "async %p, result %p stub!\n", async, result );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreGetUserPurchaseIdAsync( const XStoreContextHandle storeContextHandle, const char *serviceTicket, const char *publisherUserId, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, serviceTicket %p, publisherUserId %p, async %p stub!\n", storeContextHandle, serviceTicket, publisherUserId, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreGetUserPurchaseIdResultSize( XAsyncBlock *async, SIZE_T *size ) override
    {
        FIXME( "async %p, size %p stub!\n", async, size );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreGetUserPurchaseIdResult( XAsyncBlock *async, SIZE_T size, char *result ) override
    {
        FIXME( "async %p, result %p stub!\n", async, result );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryLicenseTokenAsync( const XStoreContextHandle storeContextHandle, const char **productIds, SIZE_T productIdsCount, const char *customDeveloperString, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, productIds %p, customDeveloperString %p, async %p stub!\n", storeContextHandle, productIds, customDeveloperString, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryLicenseTokenResultSize( XAsyncBlock *async, SIZE_T *size ) override
    {
        FIXME( "async %p, size %p stub!\n", async, size );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryLicenseTokenResult( XAsyncBlock *async, SIZE_T size, char *result ) override
    {
        FIXME( "async %p, result %p stub!\n", async, result );
        return E_NOTIMPL;
    }

    HRESULT WINAPI __PADDING__() override
    {
        FIXME( "stub!\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI __PADDING_2__() override
    {
        FIXME( "stub!\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI __PADDING_3__() override
    {
        FIXME( "stub!\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreShowPurchaseUIAsync( const XStoreContextHandle storeContextHandle, const char *storeId, const char *name, const char *extendedJsonData, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, storeId %p, name %p, extendedJsonData %p, async %p stub!\n", storeContextHandle, storeId, name, extendedJsonData, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreShowPurchaseUIResult( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreShowRateAndReviewUIAsync( const XStoreContextHandle storeContextHandle, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, async %p stub!\n", storeContextHandle, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreShowRateAndReviewUIResult( XAsyncBlock *async, XStoreRateAndReviewResult *result ) override
    {
        FIXME( "async %p, result %p stub!\n", async, result );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreShowRedeemTokenUIAsync( const XStoreContextHandle storeContextHandle, const char *token, const char **allowedStoreIds, SIZE_T allowedStoreIdsCount, BOOLEAN disallowCsvRedemption, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, token %p, allowedStoreIds %p, async %p stub!\n", storeContextHandle, token, allowedStoreIds, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreShowRedeemTokenUIResult( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryGameAndDlcPackageUpdatesAsync( const XStoreContextHandle storeContextHandle, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, async %p stub!\n", storeContextHandle, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryGameAndDlcPackageUpdatesResultCount( XAsyncBlock *async, UINT32 *count ) override
    {
        FIXME( "async %p, count %p stub!\n", async, count );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryGameAndDlcPackageUpdatesResult( XAsyncBlock *async, UINT32 count, XStorePackageUpdate *packageUpdates ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreDownloadPackageUpdatesAsync( const XStoreContextHandle storeContextHandle, const char **packageIdentifiers, SIZE_T packageIdentifiersCount, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, packageIdentifiers %p, async %p stub!\n", storeContextHandle, packageIdentifiers, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreDownloadPackageUpdatesResult( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreDownloadAndInstallPackageUpdatesAsync( const XStoreContextHandle storeContextHandle, const char **packageIdentifiers, SIZE_T packageIdentifiersCount, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, packageIdentifiers %p, async %p stub!\n", storeContextHandle, packageIdentifiers, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreDownloadAndInstallPackageUpdatesResult( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreDownloadAndInstallPackagesAsync( const XStoreContextHandle storeContextHandle, const char **storeIds, SIZE_T storeIdsCount, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, storeIds %p, async %p stub!\n", storeContextHandle, storeIds, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreDownloadAndInstallPackagesResultCount( XAsyncBlock *async, UINT32 *count ) override
    {
        FIXME( "async %p, count %p stub!\n", async, count );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreDownloadAndInstallPackagesResult( XAsyncBlock *async, UINT32 count, char **packageIdentifiers ) override
    {
        FIXME( "async %p, packageIdentifiers %p stub!\n", async, packageIdentifiers );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryPackageIdentifier( const char *storeId, SIZE_T size, char *packageIdentifier ) override
    {
        FIXME( "storeId %p, packageIdentifier %p stub!\n", storeId, packageIdentifier );
        return E_NOTIMPL;
    }

    // ------------------------------------------------------------ IXStoreImpl2

    // ------------------------------------------------------------ IXStoreImpl3

    // ------------------------------------------------------------ IXStoreImpl4
    HRESULT WINAPI XStoreShowAssociatedProductsUIAsync( const XStoreContextHandle storeContextHandle, const char *storeId, XStoreProductKind productKinds, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, storeId %p, async %p stub!\n", storeContextHandle, storeId, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreShowAssociatedProductsUIResult( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreShowProductPageUIAsync( const XStoreContextHandle storeContextHandle, const char *storeId, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, storeId %p, async %p stub!\n", storeContextHandle, storeId, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreShowProductPageUIResult( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    // ------------------------------------------------------------ IXStoreImpl5
    HRESULT WINAPI XStoreQueryAssociatedProductsForStoreIdAsync( const XStoreContextHandle storeContextHandle, const char *storeId, XStoreProductKind productKinds, UINT32 maxItemsToRetrievePerPage, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, storeId %p, async %p stub!\n", storeContextHandle, storeId, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryAssociatedProductsForStoreIdResult( XAsyncBlock *async, XStoreProductQueryHandle *productQueryHandle ) override
    {
        FIXME( "async %p, productQueryHandle %p stub!\n", async, productQueryHandle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryPackageUpdatesAsync( XStoreContextHandle storeContextHandle, const char **packageIdentifiers, SIZE_T packageIdentifiersCount, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, packageIdentifiers %p, async %p stub!\n", storeContextHandle, packageIdentifiers, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryPackageUpdatesResultCount( XAsyncBlock *async, UINT32 *count ) override
    {
        FIXME( "async %p, count %p stub!\n", async, count );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreQueryPackageUpdatesResult( XAsyncBlock *async, UINT32 count, XStorePackageUpdate *packageUpdates ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

    // ------------------------------------------------------------ IXStoreImpl6
    HRESULT WINAPI XStoreShowGiftingUIAsync( XStoreContextHandle storeContextHandle, const char *storeId, const char *name, const char *extendedJsonData, XAsyncBlock *async ) override
    {
        FIXME( "storeContextHandle %p, storeId %p, name %p, extendedJsonData %p, async %p stub!\n", storeContextHandle, storeId, name, extendedJsonData, async );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XStoreShowGiftingUIResult( XAsyncBlock *async ) override
    {
        FIXME( "async %p stub!\n", async );
        return E_NOTIMPL;
    }

private:
    static inline const char GameLicenseIdentity[] = "XStoreQueryGameLicense";
    static inline const char AddOnIdentity[] = "XStoreQueryAddOnLicenses";
    static inline const char DurablesIdentity[] = "XStoreAcquireLicenseForDurables";

    std::atomic_long ref{ 1 };
};

static XStoreImpl g_x_store;

IXStoreImpl *x_store_impl = static_cast<IXStoreImpl *>(&g_x_store);

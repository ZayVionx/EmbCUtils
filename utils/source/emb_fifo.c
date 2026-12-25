/****************************************************************************
*  Copyright 2026 ZJY <Email:zhujinyuan818@gmail.com>                       *
*                                                                           *
*  Licensed under the Apache License, Version 2.0 (the "License");          *
*  you may not use this file except in compliance with the License.         *
*  You may obtain a copy of the License at                                  *
*                                                                           *
*     http://www.apache.org/licenses/LICENSE-2.0                            *
*                                                                           *
*
*  Unless required by applicable law or agreed to in writing, software      *
*  distributed under the License is distributed on an "AS IS" BASIS,        *
*  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. *
*  See the License for the specific language governing permissions and      *
*  limitations under the License.                                           *
*                                                                           *
****************************************************************************/

/*! \note Single-producer, single-consumer (SPSC) synchronization
 *!
 *!   Figure: Index ownership and shared occupancy
 *!
 *!     +-------------+           +------------+           +------------+
 *!     |  Producer   |    +n     |   Shared   |    -n     |  Consumer  |
 *!     | wWriteIndex | --------> | wOccupancy | <-------- | wReadIndex |
 *!     +-------------+           +------------+           +------------+
 *!
 *!   Each side owns its index. Only accesses to wOccupancy require
 *!   a critical section during normal operation.
 *!
 *!   A concurrent consumer can only free slots, and a concurrent
 *!   producer can only add elements. Both sides can therefore copy
 *!   outside the critical section before committing the transfer.
 *!
 *!       Write commit : Publish n elements to the consumer.
 *!       Read commit  : Release n slots to the producer.
 *!
 *!   Between transfers, the following relation holds mathematically:
 *!
 *!       wWriteIndex = (wReadIndex + wOccupancy) mod wFifoDepth
 *!
 *!   Equal indices indicate either an empty or a full FIFO.
 *!   During a transfer, an index may advance before the count changes.
 */

/*============================ INCLUDES ======================================*/
#include "emb_fifo.h"

/*============================ MACROS ========================================*/

#undef EMB_FIFO_LOG_TAG
#define EMB_FIFO_LOG_TAG        "EMB_FIFO"

/*============================ MACROFIED FUNCTIONS ===========================*/
/*============================ TYPES =========================================*/
/*============================ PRIVATE FUNCTIONS =============================*/

EMB_STATIC_INLINE
size_t __emb_fifo_contiguous_count( uint32_t wIndex,
                                    uint32_t wFifoDepth,
                                    size_t   tElemCount )
{
    const size_t tToEnd = (size_t)wFifoDepth - wIndex;
    return (tElemCount < tToEnd)    ? tElemCount 
                                    : tToEnd;
}

EMB_STATIC_INLINE 
void __emb_fifo_advance_index(  uint32_t *pwIndex,
                                uint32_t  wStep,
                                uint32_t  wFifoDepth )
{
    const uint32_t wIndex = *pwIndex;
    const uint32_t wToEnd = wFifoDepth - wIndex;

    /* Compare before adding to avoid overflow.
     * Since wStep <= wFifoDepth, at most one wrap is needed.
     */
    *pwIndex = (wStep >= wToEnd)    ? (wStep  - wToEnd) 
                                    : (wIndex + wStep);
}

EMB_STATIC_INLINE
void __emb_fifo_commit_write( emb_fifo_t *ptThis,
                              uint32_t    wCount )
{
    emb_critical_state_t tState;

    __emb_fifo_advance_index( &ptThis->wWriteIndex,
                              wCount,
                              ptThis->tCFG.wFifoDepth );

    EMB_ENTER_CRITICAL(tState);
    ptThis->wOccupancy += wCount;
    EMB_EXIT_CRITICAL(tState);
}

EMB_STATIC_INLINE
void __emb_fifo_commit_read( emb_fifo_t *ptThis,
                             uint32_t    wCount )
{
    emb_critical_state_t tState;

    __emb_fifo_advance_index( &ptThis->wReadIndex,
                              wCount,
                              ptThis->tCFG.wFifoDepth );

    EMB_ENTER_CRITICAL(tState);
    ptThis->wOccupancy -= wCount;
    EMB_EXIT_CRITICAL(tState);
}

/*============================ GLOBAL VARIABLES ==============================*/
/*============================ LOCAL VARIABLES ===============================*/
/*============================ PROTOTYPES ====================================*/
/*============================ IMPLEMENTATION ================================*/
bool emb_fifo_init(emb_fifo_t *ptThis, const emb_fifo_cfg_t *ptCFG)
{
    emb_assert(ptThis            != NULL);
    emb_assert(ptCFG             != NULL);
    emb_assert(ptCFG->pchBuffer  != NULL);
    emb_assert(ptCFG->wElemBytes != 0U);
    emb_assert(ptCFG->wFifoDepth != 0U);

    if ((ptThis            == NULL) ||
        (ptCFG             == NULL) ||
        (ptCFG->pchBuffer  == NULL) ||
        (ptCFG->wElemBytes == 0U)   ||
        (ptCFG->wFifoDepth == 0U)) {
        emb_log_error("[%s] Initialization failed: invalid arguments",
                      EMB_FIFO_LOG_TAG);
        return false;
    }

    /*! Multiplying the dimensions first could overflow size_t. */
    if (ptCFG->wFifoDepth > SIZE_MAX / ptCFG->wElemBytes) {
        emb_log_error(
            "[%s] Init failed: required storage exceeds SIZE_MAX\r\n"
            "  |-- Element size     : %" PRIu32 " B\r\n"
            "  `-- Capacity         : %" PRIu32 " elements",
            EMB_FIFO_LOG_TAG, ptCFG->wElemBytes, ptCFG->wFifoDepth
        );
        return false;
    }

    ptThis->tCFG        = *ptCFG;
    ptThis->wOccupancy  = 0U;
    ptThis->wReadIndex  = 0U;
    ptThis->wWriteIndex = 0U;

    emb_log_info(
        "[%s] Initialization complete\r\n"
        "  |-- Element size     : %" PRIu32 " B\r\n"
        "  |-- Capacity         : %" PRIu32 " element%s\r\n"
        "  `-- Required storage : %zu B",
        EMB_FIFO_LOG_TAG,
        ptThis->tCFG.wElemBytes,
        ptThis->tCFG.wFifoDepth,
        ptThis->tCFG.wFifoDepth == 1U ? "" : "s",
        (size_t)ptThis->tCFG.wElemBytes * (size_t)ptThis->tCFG.wFifoDepth
    );
    return true;
}

bool emb_fifo_put(emb_fifo_t *ptThis, const void *pvSource)
{
    emb_assert(ptThis   != NULL);
    emb_assert(pvSource != NULL);

    if ((ptThis == NULL) || (pvSource == NULL)) {
        return false;
    }

    if (emb_fifo_is_full(ptThis)) {
        return false;
    }

    /*! \note Writing C to the last slot wraps the write index to 0.
     *!
     *!   Figure: Put C
     *!
     *!       Slot      0   1   2   3   4   5
     *!               +---+---+---+---+---+---+
     *!       Before  | . | . | . | A | B | . |  R=3  W=5
     *!               +---+---+---+---+---+---+
     *!       After   | . | . | . | A | B | C |  R=3  W=0
     *!               +---+---+---+---+---+---+
     */
    uint8_t *pchDestination = ptThis->tCFG.pchBuffer 
                            + (size_t)ptThis->wWriteIndex 
                            * ptThis->tCFG.wElemBytes;
    memcpy(pchDestination, pvSource, ptThis->tCFG.wElemBytes);

    __emb_fifo_commit_write(ptThis, 1U);

    return true;
}

bool emb_fifo_get(emb_fifo_t *ptThis, void *pvDestination)
{
    emb_assert(ptThis        != NULL);
    emb_assert(pvDestination != NULL);

    if ((ptThis == NULL) || (pvDestination == NULL)) {
        return false;
    }

    if (emb_fifo_is_empty(ptThis)) {
        return false;
    }

    /*! \note Reading A frees slot 5 without clearing its bytes.
     *!
     *!   Figure: Get A
     *!
     *!       Slot      0   1   2   3   4   5
     *!               +---+---+---+---+---+---+
     *!       Before  | B | C | . | . | . | A |  R=5  W=2
     *!               +---+---+---+---+---+---+
     *!       After   | B | C | . | . | . | . |  R=0  W=2  --> A
     *!               +---+---+---+---+---+---+
     */
    const uint8_t *pchSource = ptThis->tCFG.pchBuffer 
                             + (size_t)ptThis->wReadIndex
                             * ptThis->tCFG.wElemBytes;
    memcpy(pvDestination, pchSource, ptThis->tCFG.wElemBytes);

    __emb_fifo_commit_read(ptThis, 1U);

    return true;
}

bool emb_fifo_peek(const emb_fifo_t *ptThis, void *pvDestination)
{
    emb_assert(ptThis        != NULL);
    emb_assert(pvDestination != NULL);

    if ((ptThis == NULL) || (pvDestination == NULL)) {
        return false;
    }

    if (emb_fifo_is_empty(ptThis)) {
        return false;
    }

    /*! \note Copy the oldest element without advancing wReadIndex.
     *!
     *!   Figure: Non-destructive read
     *!
     *!       Slot      0   1   2   3   4   5
     *!               +---+---+---+---+---+---+
     *!       FIFO    | B | C | . | . | . | A |  R=5  W=2
     *!               +---+---+---+---+---+---+
     *!                                     |
     *!                                     +-----> [ A ]
     *!
     *!       Both indices and the occupancy remain unchanged.
     */
    const uint8_t *pchSource = ptThis->tCFG.pchBuffer 
                             + (size_t)ptThis->wReadIndex
                             * ptThis->tCFG.wElemBytes;
    memcpy(pvDestination, pchSource, ptThis->tCFG.wElemBytes);

    return true;
}

size_t emb_fifo_in(emb_fifo_t *ptThis, const void *pvSource, size_t tElemCount)
{
    emb_assert(ptThis   != NULL);
    emb_assert(pvSource != NULL);

    if ((ptThis == NULL) || (pvSource == NULL)) {
        return 0U;
    }

    const size_t tAvailable  = emb_fifo_avail(ptThis);
    const size_t tWriteCount = tElemCount < tAvailable 
                             ? tElemCount : tAvailable;

    if (tWriteCount == 0U) {
        return 0U;
    }

    const uint32_t wWriteIndex = ptThis->wWriteIndex;
    const size_t tElemBytes = ptThis->tCFG.wElemBytes;

    /*! \note A transfer that crosses the end of the FIFO requires
     *!       two contiguous copies.
     *!
     *!   Figure: Two-segment write
     *!
     *!       Source  [ A | B ] [ C | D ]
     *!                  [1]       [2]
     *!
     *!       Slot      0   1   2   3   4   5
     *!               +---+---+---+---+---+---+
     *!       Before  | . | . | . | X | . | . |  R=3  W=4
     *!               +---+---+---+---+---+---+
     *!       After   | C | D | . | X | A | B |  R=3  W=2
     *!               +---+---+---+---+---+---+
     *!                 [2]             [1]
     *!
     *!       [1] tFirstBytes  : Copy to the current write position.
     *!       [2] tSecondBytes : Copy the remainder to slot 0.
     */
    const size_t tFirstCount = __emb_fifo_contiguous_count( wWriteIndex,
                                                            ptThis->tCFG.wFifoDepth,
                                                            tWriteCount );

    const size_t tByteOffset  = (size_t)wWriteIndex * tElemBytes;
    const size_t tFirstBytes  = tFirstCount * tElemBytes;
    const size_t tSecondBytes = (tWriteCount - tFirstCount) * tElemBytes;

    uint8_t *pchBuffer = ptThis->tCFG.pchBuffer;
    const uint8_t *pchSource = pvSource;
    memcpy(pchBuffer + tByteOffset, pchSource, tFirstBytes);
    
    if (tSecondBytes != 0U) {
        memcpy(pchBuffer, pchSource + tFirstBytes, tSecondBytes);
    }

    /* Publish both regions together, even for a partial write. */
    __emb_fifo_commit_write(ptThis, (uint32_t)tWriteCount);

    return tWriteCount;
}

size_t emb_fifo_out(emb_fifo_t *ptThis, void *pvDestination, size_t tElemCount)
{
    emb_assert(ptThis        != NULL);
    emb_assert(pvDestination != NULL);

    if ((ptThis == NULL) || pvDestination == NULL) {
        return 0U;
    }

    const size_t tOccupancy = emb_fifo_len(ptThis);
    const size_t tReadCount = tElemCount < tOccupancy
                            ? tElemCount : tOccupancy;

    if (tReadCount == 0U) {
        return 0U;
    }

    const uint32_t wReadIndex = ptThis->wReadIndex;
    const size_t tElemBytes = ptThis->tCFG.wElemBytes;

    /*! \note A wrapped read preserves FIFO order by copying the
     *!       end of the storage before its beginning.
     *!
     *!   Figure: Two-segment read
     *!
     *!       Slot      0   1   2   3   4   5
     *!                 [2]             [1]
     *!               +---+---+---+---+---+---+
     *!       Before  | C | D | X | . | A | B |  R=4  W=3
     *!               +---+---+---+---+---+---+
     *!       After   | . | . | X | . | . | . |  R=2  W=3
     *!               +---+---+---+---+---+---+
     *!
     *!       Output  [ A | B ] [ C | D ]
     *!                  [1]       [2]
     *!
     *!       [1] tFirstBytes  : Copy from the current read position.
     *!       [2] tSecondBytes : Copy the remainder from slot 0.
     */
    const size_t tFirstCount = __emb_fifo_contiguous_count( wReadIndex,
                                                            ptThis->tCFG.wFifoDepth,
                                                            tReadCount  );

    const size_t tByteOffset  = (size_t)wReadIndex * tElemBytes;
    const size_t tFirstBytes  = tFirstCount * tElemBytes;
    const size_t tSecondBytes = (tReadCount - tFirstCount) * tElemBytes;

    const uint8_t *pchBuffer = ptThis->tCFG.pchBuffer;
    uint8_t *pchDestination = pvDestination;
    memcpy(pchDestination, pchBuffer + tByteOffset, tFirstBytes);

    if (tSecondBytes != 0U) {
        memcpy(pchDestination + tFirstBytes, pchBuffer, tSecondBytes);
    }

    /* Publish only the elements actually copied. */
    __emb_fifo_commit_read(ptThis, (uint32_t)tReadCount);

    return tReadCount;
}

size_t emb_fifo_skip(emb_fifo_t *ptThis, size_t tElemCount)
{
    emb_assert(ptThis != NULL);

    if (ptThis == NULL) {
        return 0U;
    }

    const size_t tOccupancy = emb_fifo_len(ptThis);
    const size_t tCount = tElemCount < tOccupancy
                        ? tElemCount : tOccupancy;

    if (tCount != 0U) {
        __emb_fifo_commit_read(ptThis, (uint32_t)tCount);
    }

    return tCount;
}

void emb_fifo_reset(emb_fifo_t *ptThis)
{
    emb_assert(ptThis != NULL);

    if (ptThis == NULL) {
        return;
    }

    ptThis->wOccupancy  = 0U;
    ptThis->wReadIndex  = 0U;
    ptThis->wWriteIndex = 0U;
}


/*============================ END ===========================================*/

#include "transport_can.h"
#include "ringbuf.h"

#define CAN_ID_RX 0x123
#define CAN_ID_TX 0x321

static uint8_t rx_storage[256];
static ringbuf_t rx_rb;

/// @brief utilezes hal 2 send can frame
static int can_write(void *ctx, const uint8_t *data, size_t len)
{
    CAN_HandleTypeDef *hcan = ctx;
    // can header consists of 11 bits standard id, 1 bit ide, 1 bit rtr, 4 bits dlc
    // where ide bit is 0 for standard id, 1 for extended id & rtr bit is 0 for data frame, 1 for remote frame
    CAN_TxHeaderTypeDef hdr = { 
        .StdId = CAN_ID_TX,
        .IDE = CAN_ID_STD,
        .RTR = CAN_RTR_DATA
    };
    size_t sent = 0;
    uint32_t mailbox;
    uint32_t start = HAL_GetTick();

    while (sent < len) {
        if (HAL_GetTick() - start > 100) {
            return -1; // timeout
        }
        // HAL_CAN_GetTxMailBoxesFreeLevel returns the number of free mailboxes (0-3), 
        // where mailbox is essentialy buffer 4 outgoin frame can 
        if (HAL_CAN_GetTxMailboxesFreeLevel(hcan) == 0) {
            continue; // wait for mailbox to be free
        }

        // if len - sent > 8, we need to send multiple frames, so we send 8 bytes at a time
        hdr.DLC = (len - sent > 8) ? 8 : len - sent;

        // HAL_CAN_AddTxMessage adds a message to the transmit mailbox, and returns HAL_OK if successful
        // we pass header, data pointer offset by sent, & mailbox pointer to receive the mailbox number
        // addtxmessage push hdr.DLC bytes 8B 2 data field of can frame to mailbox, and mailbox will be sent when can bus is free
        if (HAL_CAN_AddTxMessage(hcan, &hdr, data + sent, &mailbox) != HAL_OK) {
            return -1; // error
        }

        sent += hdr.DLC;
    }

    return (int)sent;
}

/// @brief we just pop data 4m ring buffer
static int can_read(void *ctx, uint8_t *buf, size_t len) {
    (void)ctx; // unused
    size_t n = 0;

    // ringbuf_pop pops data 4m ring buffer & saves it 2 buf[n]
    while (n < len && ringbuf_pop(&rx_rb, &buf[n])) {
        n++;
    }

    return (int)n;
}

/// @brief getting can msg data & store it in ring buffer 
// after that we can using can_read just pop the data and get it
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan) {
    CAN_RxHeaderTypeDef hdr;
    uint8_t data[8];

    // getting 8B of data 
    if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &hdr, data) != HAL_OK) {
        return; // error
    }
    // if the message is not from our expected id, we ignore it
    if (hdr.IDE != CAN_ID_STD || hdr.StdId != CAN_ID_RX) {
        return; // not our message
    }

    for (uint32_t i = 0; i < hdr.DLC; i++) {
        ringbuf_push(&rx_rb, data[i]); // push data[i] 2 ring buffer
    }
}

void transport_can_init(transport_t *t, CAN_HandleTypeDef *hcan) {
    // CAN_FILTERMODE_IDMASK means that we will use a mask to filter the incoming messages
    // CAN_FILTERSCALE_32BIT means that we will use a 32-bit filter
    // CAN_FILTER_FIFO0 means that we will use FIFO0 for the incoming messages
    // FilterActivation = ENABLE means that we will enable the filter
    CAN_FilterTypeDef filter = {
        .FilterMode = CAN_FILTERMODE_IDMASK,
        .FilterScale = CAN_FILTERSCALE_32BIT,
        .FilterFIFOAssignment = CAN_FILTER_FIFO0,
        .FilterActivation = ENABLE,
    };

    ringbuf_init(&rx_rb, rx_storage, sizeof(rx_storage)); // init ring buffer with storage & size

    // config filter & start can & activate notification for rx fifo 0 msg pending
    // HAL_CAN_ActivateNotification enables the interrupt for the specified notification, 
    // in this case, we want to be notified when a message is pending in FIFO0
    if (HAL_CAN_ConfigFilter(hcan, &filter) != HAL_OK 
        || HAL_CAN_Start(hcan) != HAL_OK 
        || HAL_CAN_ActivateNotification(hcan, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK) {
        // handle error
        Error_Handler();
    }

    t->write = can_write;
    t->read = can_read;
    t->ctx = hcan;
}
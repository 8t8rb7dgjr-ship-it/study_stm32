#include "can.h"
#include "main.h"

extern FDCAN_HandleTypeDef hfdcan1;

int16_t  g_speed;
int16_t  g_current;
uint16_t g_angle;
uint8_t  g_temp;
uint8_t  g_id;

static volatile uint32_t m_tick;
static volatile uint8_t  m_seen;

static void put_i16(uint8_t *p, int16_t v)
{
    uint16_t u = (uint16_t)v;
    p[0] = (uint8_t)(u >> 8);
    p[1] = (uint8_t)(u & 0xFF);
}

static void send_frame(uint16_t id, int16_t a, int16_t b, int16_t c, int16_t d)
{
    FDCAN_TxHeaderTypeDef tx;
    uint8_t data[8];

    tx.Identifier          = id;
    tx.IdType              = FDCAN_STANDARD_ID;
    tx.TxFrameType         = FDCAN_DATA_FRAME;
    tx.DataLength          = FDCAN_DLC_BYTES_8;
    tx.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
    tx.BitRateSwitch       = FDCAN_BRS_OFF;
    tx.FDFormat            = FDCAN_CLASSIC_CAN;
    tx.TxEventFifoControl  = FDCAN_NO_TX_EVENTS;
    tx.MessageMarker       = 0;

    put_i16(&data[0], a);
    put_i16(&data[2], b);
    put_i16(&data[4], c);
    put_i16(&data[6], d);

    (void)HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &tx, data);
}

void CAN_Init(void)
{
    FDCAN_FilterTypeDef f;

    f.IdType       = FDCAN_STANDARD_ID;
    f.FilterIndex  = 0;
    f.FilterType   = FDCAN_FILTER_MASK;
    f.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
    f.FilterID1    = 0x000;
    f.FilterID2    = 0x000;               /* mask=0：标准帧全收，先不纠结 ID */

    (void)HAL_FDCAN_ConfigFilter(&hfdcan1, &f);
    (void)HAL_FDCAN_ConfigGlobalFilter(&hfdcan1, FDCAN_REJECT, FDCAN_REJECT,
                                       FDCAN_REJECT_REMOTE, FDCAN_REJECT_REMOTE);
    (void)HAL_FDCAN_Start(&hfdcan1);
}

/* 单电机台架专用：4 个槽位 + 两个 ID 都发同一个值，不管电调 ID 是几都能转。
   接第二个电机前必须改成按 ID 填槽！ */
void CAN_SendCurrentAll(int16_t cur)
{
    send_frame(0x200, cur, cur, cur, cur);
    send_frame(0x1FF, cur, cur, cur, cur);
}

void CAN_ReadMotor(void)
{
    FDCAN_RxHeaderTypeDef rx;
    uint8_t buf[8];

    while (HAL_FDCAN_GetRxFifoFillLevel(&hfdcan1, FDCAN_RX_FIFO0) > 0)
    {
        if (HAL_FDCAN_GetRxMessage(&hfdcan1, FDCAN_RX_FIFO0, &rx, buf) != HAL_OK)
            break;

        if (rx.Identifier < 0x201 || rx.Identifier > 0x208)
            continue;                     /* 不是电机反馈，丢掉 */

        g_angle   = (uint16_t)(((uint16_t)buf[0] << 8) | buf[1]);
        g_speed   = (int16_t) (((uint16_t)buf[2] << 8) | buf[3]);
        g_current = (int16_t) (((uint16_t)buf[4] << 8) | buf[5]);
        g_temp    = buf[6];
        g_id      = (uint8_t)(rx.Identifier - 0x200);
        m_tick    = HAL_GetTick();
        m_seen    = 1;
    }
}

uint8_t CAN_MotorOnline(void)
{
    return (m_seen && (HAL_GetTick() - m_tick < 50));
}

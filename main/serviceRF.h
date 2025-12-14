#ifndef __SERVICE_RF_H__
#define __SERVICE_RF_H__

// #include "n32g030.h"
#include <stdio.h>
#include <stdint.h>
#include "cmt2300a_hal.h"
#include "radio.h"
#include "typedefs.h"
// #include "serviceMotor.h"
// #include "serviceIO.h"
#include <string.h>
#include "defines.h"
#include "c_implement.h"
typedef uint8_t byte;
//Control(Issue and report)
#define DPID_CONTROL 1
//Curtain position setting(Issue and report)
#define DPID_PERCENT_CONTROL 2
//Current curtain position(Only report)
#define DPID_PERCENT_STATE 3
//Mode(Issue and report)
#define DPID_MODE 4
//Pull and run(Issue and report)
#define DPID_AUTO_POWER 6
//Work State(Only report)
#define DPID_WORK_STATE 7
//Total Time animation run(Only report)
#define DPID_TIME_TOTAL 10
//Situation_set(Only report)
#define DPID_SITUATION_SET 11
//Curtain Fault(Only report)
#define DPID_FAULT 12
//battery_percentage(Only report)
#define DPID_BATTERY_PERCENTAGE 13
//End default(Issue and report)
#define DPID_END_DEFAULT 101
//Start learning(Only issue)
#define DPID_LEARNING 102
//Current Temperature(Only report)
#define DPID_TEMP_CURRENT 103
//Current luminosity(Only report)
#define DPID_LIGHT_CURRENT 104
//Set temperature(Issue and report)
#define DPID_TEMP_SET 105
//Light Set(Issue and report)
#define DPID_LIGHT_SET 106
//Reset device(Only issue)
#define DPID_RESET 107
//Bind(Issue and report)
#define DPID_PAIR 108
//Update timing information(Only issue)
#define DPID_CHECK 109

#define DPID_CONTROL_OPEN 0
#define DPID_CONTROL_STOP 1
#define DPID_CONTROL_CLOSE 2
#define DPID_CONTROL_CONTINUE 3
#define DPID_CONTROL_LEFT 110
//Local Timer(Issue and report)
#define DPID_LOCAL_TIMER 111
//Control_right(Issue and report)
#define DPID_CONTROL_RIGHT 112
//Master position(Only issue)
#define DPID_MASTER_POSITION 113
//Detect master(Only issue)
#define DPID_DETECT_MASTER 114
//remote_add(Only issue)
#define DPID_REMOTE_ADD 115
//pair_second_curtain(Only issue)
#define DPID_PAIR_SECOND_CURTAIN 116
//Battery percent slave(Only report)
#define DPID_BATTERY_PERCENT_SLAVE 117
//Alarm Index(Only issue)
#define DPID_ALARM_INDEX 118
//Action(Only issue)
#define DPID_ALARM_ACTION 119
//Alarm Repeat(Only issue)
#define DPID_ALARM_REPEAT 120
//Alarm Hour(Only issue)
#define DPID_ALARM_HOUR 121
//Alarm Minutes(Only issue)
#define DPID_ALARM_MINUTES 122
//Alarm Active(Only issue)
#define DPID_ALARM_ACTIVE 123

/*Led1-PB1,Led2-PB6,Led3-PB7*/
#define PORT_GROUP  GPIOB
#define LED1_PORT   GPIOB
#define LED2_PORT   GPIOB
#define LED3_PORT   GPIOB
#define LED1_PIN    GPIO_PIN_0
#define LED2_PIN    GPIO_PIN_14
#define LED3_PIN    GPIO_PIN_2

// #define LPUARTx             USART1
// #define LPUARTx_CLK         RCC_APB2_PERIPH_USART1
// #define LPUARTx_RCC_CLK_FOR_RF     RCC_APB1_PERIPH_LPUART
// #define LPUARTx_GPIO_FOR_RF        GPIOA
// #define LPUARTx_GPIO_CLK_FOR_RF    RCC_APB2_PERIPH_GPIOA
// #define LPUARTx_RxPin_FOR_RF       GPIO_PIN_10
// #define LPUARTx_TxPin_FOR_RF       GPIO_PIN_9
// #define LPUARTx_Rx_GPIO_AF_FOR_RF  GPIO_AF4_USART1
// #define LPUARTx_Tx_GPIO_AF_FOR_RF  GPIO_AF4_USART1

/* RF message type */
#define MODE_PAIR 0x02
#define MODE_REMOTE_SEND 0x03
#define MODE_MASTER_SEND 0x04
#define MODE_SLAVE_SEND 0x05
#define MODE_SENSOR_SEND 0x07
#define MODE_GATEWAY_PAIR 0x21
#define MODE_GATEWAY_SEND 0x22
#define MODE_CURTAIN_SEND 0x23
#define MODE_CURTAIN_SLEEP 0x24
#define MODE_GATEWAY_WAKE_CURTAIN 0x25
#define MODE_SYNC 0x30

/*RF Command code */
// MODE_PAIR
#define RQ_ADD_NEW_REMOTE 0x01
// #define RQ_ADD_SECOND_REMOTE 0x02
#define RQ_PAIR_SLAVE 0x03
#define RP_PAIR_SLAVE 0x04
#define RQ_ADD_CURTAIN 0x99

// MODE_SLAVE_SEND
#define RP_SLAVE_ENABLE 0x01
#define RP_SLAVE_POSITION 0x02
#define RP_SLAVE_DONE 0x03

//MODE_REMOTE_SEND && MODE_MASTER_SEND
#define RQ_CURTAIN_OPEN             0x01
#define RQ_CURTAIN_CLOSE            0x02
#define RQ_CURTAIN_STOP             0x03
#define RQ_CURTAIN_TO_LEFT      0x04
#define RQ_CURTAIN_TO_RIGHT     0x05
#define RQ_CURTAIN_LEARN_ROUTE      0x06
#define RQ_CURTAIN_LEARN_ROUTE_START_1ST 0x16
#define RQ_CURTAIN_LEARN_ROUTE_STOP_1ST  0x26
#define RQ_CURTAIN_LEARN_ROUTE_START_2ND 0x36
#define RQ_CURTAIN_LEARN_ROUTE_STOP_2ND  0x46
#define RQ_CURTAIN_LEARN_ROUTE_DELETE_ROUTE                          0x76
#define RQ_CURTAIN_LEARN_ROUTE_END_DEFAULT_LEFT                0x86
#define RQ_CURTAIN_LEARN_ROUTE_END_DEFAULT_RIGHT        0x96
#define RQ_CURTAIN_FACTORY_RESET      0x07
#define RQ_SLAVE_ENABLE      0x08
#define RQ_SLAVE_GO_TO      0x09
#define RQ_DEVICE_WAKE      0x10
#define RQ_ADD_SECOND_REMOTE      0x11
#define RQ_DELETE_REMOTE      0x12
#define RQ_ADD_GATEWAY      0x13
#define RQ_DETECH_MASTER      0x14


// MODE_SYNC
#define RQ_SYNC 0x01

//DEVICE ROLE
#define SINGLE_DEVICE 0
#define SINGLE_DEVICE_PRE_PAIR_REMOTE 1
#define SINGLE_DEVICE_PAIR_REMOTE 2
#define PRE_MASTER_DEVICE 3
#define MASTER_DEVICE 4
#define PRE_SLAVE_DEVICE 5
#define SLAVE_DEVICE 6
#define SINGLE_DEVICE_LEARN 7
#define MASTER_DEVICE_LEARN 8
#define SLAVE_DEVICE_LEARN 9
#define SINGLE_DEVICE_PRE_PAIR_APP 10
// #define SINGLE_DEVICE_PAIR_APP 11
#define REMOTE_DEVICE 12
#define REMOTE_DEVICE_PRE_PAIR 13
#define REMOTE_DEVICE_PAIR 14
#define REMOTE_DEVICE_PRE_TEACH 15
#define REMOTE_DEVICE_TEACH 16
#define PRE_DUAL_DEVICE_PAIR 17
#define RF_MODULE_ERROR 18

#define GATEWAY_DEVICE 19
#define GATEWAY_DEVICE_PRE_PAIR_CURTAIN 20
#define GATEWAY_DEVICE_PAIR_CURTAIN 21
#define GATEWAY_DEVICE_PRE_PAIR_APP 22
#define GATEWAY_DEVICE_PAIR_APP 23




//ENCODE / DECODE
#define ENCODE 0
#define DECODE 1

#define RQ_ADD_NEW_REMOTE_SEND 2
#define RQ_ADD_NEW_REMOTE_RECEIVE 1

#define RQ_PAIR_SLAVE_SEND 1
#define RQ_PAIR_SLAVE_RECEIVE 1

#define RP_PAIR_SLAVE_SEND 5
#define RP_PAIR_SLAVE_RECEIVE 1

#define RQ_CURTAIN_COMMAND_SEND 1
#define RQ_CURTAIN_COMMAND_RECEIVE 1000

#define RQ_ADD_SECOND_REMOTE_SEND 2
#define RQ_ADD_SECOND_REMOTE_RECEIVE 1

#define RQ_ADD_NEW_GATEWAY_SEND 2
#define RQ_ADD_NEW_GATEWAY_RECEIVE 1

#define SYSTICK_10MS (uint32_t) 100

#define RQ_ADD_NEW_REMOTE_RECEIVE_TIME_OUT 1000
#define RQ_PAIR_SLAVE_RECEIVE_TIME_OUT 30000
#define RP_PAIR_SLAVE_RECEIVE_TIME_OUT 10000
#define BUTTON_RQ_CURTAIN_LEARN_ROUTE_HOLD_TIME 300

#define RF_PACKET_SIZE 32 /* Define the payload size here */

#define TASK_SERVICE_INIT_FAIL 5

#define UID_CURTAIN_1_ADDRESS_OFFSET_START 0
#define UID_CURTAIN_1_ADDRESS_OFFSET_END 8

#define UID_CURTAIN_2_ADDRESS_OFFSET_START 12
#define UID_CURTAIN_2_ADDRESS_OFFSET_END 20

#define UID_REMOTE_1_ADDRESS_OFFSET_START 24
#define UID_REMOTE_1_ADDRESS_OFFSET_END 32

#define UID_REMOTE_2_ADDRESS_OFFSET_START 36
#define UID_REMOTE_2_ADDRESS_OFFSET_END 44

#define ROLE_SWITCH_ADDRESS_OFFSET 48

#define ROUTER_STEP_ADDRESS_OFFSET 52

#define APP_CONNECT_ADDRESS_OFFSET 56

#define ADDRESS_BLOCK 4

#define NO_PRESS 0
#define BUTTON_1 1
#define BUTTON_2 2
#define BUTTON_3 3
#define BUTTON_4 4
#define BUTTON_5 5
#define BUTTON_PAIR 6

#define LED_BLINK_PERIOD 10
typedef enum
{
    FAILED = 0,
    PASSED = !FAILED
} TestStatus;

// int fputc(int ch, FILE* f);
// extern volatile U8 g_switch_button_id;
extern uint8_t role_switch;
extern uint8_t pre_role_switch;
// extern uint8_t buffertx_ready;
// extern uint8_t buffertx_Block;
// extern uint8_t buffertx[20];
#ifdef __cplusplus
extern "C" {
#endif
void M_Delay(uint32_t count);
// void RCC_Configuration(uint32_t LPUART_CLK_SRC);
void GPIO_Configuration(void);
// void GPIO_interrupt_config(uint32_t Pull, GPIO_Module* GPIOx, uint16_t Pin, uint32_t exti_line, uint8_t port_source, uint8_t pin_source, IRQn_Type _IRQn); 
// void RF_remote_sw_config(void);

void RF_Service_gateway_start(void);
void RF_Refresh_work(void);
void OnMaster(void);
void OnSlave(void);
// void OnCurtainSendRemoteUID(void);
void OnCurtainSendCommand(uint8_t mode, uint8_t _commmand);
// void OnCurtainPairRemote(void);
// void OnDualMotorPair(void);
void OnGatewayPairCurtain(void);
void OnGatewayCheckButton(void);
void OnGatewaySendCommand(uint8_t mode, uint8_t data[]);
void Curtain_Send_Close_Command(void);
void Curtain_Send_Stop_Command(void);
// void OnGatewaySendCommand(uint8_t mode, uint8_t data);
void message_handle(uint8_t _mes[]);
uint8_t message_uid_send_check(uint8_t _mes[]);

uint8_t getCheckSum(uint8_t _mes[], uint8_t pack_len);

void print_role_switch(uint8_t role_switch, uint8_t _option);

void set_device_is_sleep(uint8_t value);
uint8_t get_device_is_sleep();

void send_packet(uint8_t *payload, uint16_t data_len);
void send_dps_bool(uint8_t dps_id, uint8_t value);
void send_dps_value(uint8_t dps_id, uint32_t value);
void send_dps_enum(uint8_t dps_id, uint8_t enum_val);
void send_dps_string(uint8_t dps_id, const char *str);

#ifdef __cplusplus
}
#endif
#endif

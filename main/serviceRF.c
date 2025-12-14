#include "serviceRF.h"
#include <stdbool.h>
// #include <cstddef>

static uint8_t g_rxBuffer[RF_PACKET_SIZE]; /* RF Rx buffer */
static uint8_t g_txBuffer[RF_PACKET_SIZE]; /* RF Tx buffer */
// volatile U8 g_switch_button_id = 0;

uint8_t pair_twin_curtain = 0;
uint8_t role_switch = GATEWAY_DEVICE;
uint8_t pre_role_switch = GATEWAY_DEVICE;
uint8_t tuya_to_RF = 1;
uint8_t device_is_sleep = 0;

// unsigned long int messageID = 0;
uint8_t rx_num_of_mes = 0;
uint8_t tx_num_of_mes = 0;

byte uid_gateway_1[6] = { 0 };
byte uid_curtain_1[6] = { 0 };
byte uid_curtain_2[6] = { 0 };


/* Manages the master operation */
void OnMaster(void) {
  uint8_t state = RF_Process();
  // log_debug("OnMaster - state: %d", state);
  switch (state) {
    case RF_IDLE:
      {
        // log_debug("RF_TX_IDLE\n");
        RF_StartTx(g_txBuffer, RF_PACKET_SIZE, INFINITE);
        break;
      }

    case RF_TX_DONE:
      {
        log_debug("RF_TX_DONE\n");
        state = RF_IDLE;

        // for (uint8_t i = 0; i < RF_PACKET_SIZE; i++) {
        //     char string[1];
        //     sprintf(string, "%d", g_txBuffer[i]);
        //     log_debug(string);
        //     log_debug(";");
        // }
        // log_debug("\n");
        tx_num_of_mes--;
        break;
      }

    case RF_ERROR:
      {
        log_debug("RF_ERROR\n");
        // sprintf(str, "error: %d\n", ++g_nErrCount);
        // log_debug(str);
        break;
      }

    case RF_BUSY:
      {
        // log_debug("RF_BUSY\n");
        // log_debug(">");
        break;
      }
    default:
      {
        log_debug("UN KNOW\n");
        break;
      }
  }
  // m_system_delay_ms(50);
}

void OnSlave(void) {

  uint8_t state = RF_Process();

  switch (state) {
    case RF_IDLE:
      {
        //        log_debug("RF_RX_IDLE\n");
        RF_StartRx(g_rxBuffer, RF_PACKET_SIZE, INFINITE);
        break;
      }

    case RF_RX_DONE:
      {
        log_debug("RF_RX_DONE\n");
        // for (uint8_t i = 0; i < RF_PACKET_SIZE; i++) {
        //     log_debug("%02x;",g_rxBuffer[i]);
        // }
        // log_debug("\n");
        message_handle(g_rxBuffer);
        state = RF_IDLE;
        rx_num_of_mes--;
        break;
      }
    case RF_ERROR:
      {
        log_debug("RF_ERROR\n");
        // sprintf(str, "error: %d", ++g_nErrCount);
        // log_debug(str);
        RF_Service_gateway_start();
        break;
      }
    case RF_BUSY:
      {
        // log_debug("RF_BUSY\n");
        // log_debug("<");
        break;
      }
    default:
      {
        log_debug("UN KNOW\n");
        break;
      }
  }
  // CMT2300A_DelayMs(10);
}

void RF_Refresh_work(void) {
  CMT2300A_ClearInterruptFlags();
  CMT2300A_GoSleep();
  RF_SetStatus(RF_STATE_IDLE);
  rx_num_of_mes = 0;
  tx_num_of_mes = 0;
}

void RF_Service_gateway_start(void) {

  led_solid = false;
  uint8_t task_fail = 0;
  log_debug("RF init start \n");
  while (1) {
    if (RF_Init() == TRUE) {
      log_debug("RF init done!\n");
      task_fail = 0;
      break;
    } else {
      // log_debug("RF init fail, reinit\n");
      task_fail++;
      if (task_fail >= TASK_SERVICE_INIT_FAIL) {
        log_debug("RF can't init, give up\n");
        role_switch = RF_MODULE_ERROR;
        break;
      }
    }
  }
  while (1) {
    if (CMT2300A_IsExist() == 1) {
      log_debug("CMT2300A had been found!\n");
      task_fail = 0;
      break;
    } else {
      // log_debug("CMT2300A not found!\n");
      task_fail++;
      if (task_fail >= TASK_SERVICE_INIT_FAIL) {
        log_debug("CMT2300A can't find, give up\n");
        role_switch = RF_MODULE_ERROR;
        break;
      }
      M_Delay(0x28FFFF);
    }
  }

  if (task_fail == 0) {
    // GPIO_interrupt_config(GPIO_PULL_DOWN, RF_RX_OK_IN_PORT, RF_RX_OK_IN_PIN, RF_RX_OK_IN_EXTI_LINE, RF_RX_OK_IN_PORT_SOURCE, RF_RX_OK_IN_PIN_SOURCE, RF_RX_OK_IN_IRQn);
    // GPIO_interrupt_config(GPIO_PULL_DOWN, MOTOR_S1_IN_PORT, MOTOR_S1_IN_PIN, MOTOR_S1_IN_EXTI_LINE, MOTOR_S1_IN_PORT_SOURCE, MOTOR_S1_IN_PIN_SOURCE, MOTOR_S1_IN_IRQn);
    // flash_read_all_active_value();
    // m_GetUID();
    //flash_read_all_active_value();
    // print_role_switch(role_switch, 0);
    // log_info("\n");
    if (readBytesFromPrefs("ospreydb", "gatewaymac", uid_gateway_1, 6)) {
      log_debug("MAC gateway đã lưu: ");
      for (int i = 0; i < 6; i++) {
        log_debug("%02X ", uid_gateway_1[i]);
      }
      log_debug("\n");
    } else {
      log_debug("Chưa có MAC gateway trong Preferences hoặc sai kích thước");
    }

    if (readBytesFromPrefs("ospreydb", "curtain1mac", uid_curtain_1, 6)) {
      log_debug("MAC curtain đã lưu: ");
      for (int i = 0; i < 6; i++) {
        log_debug("%02X ", uid_curtain_1[i]);
      }
      log_debug("\n");
    } else {
      log_debug("Chưa có MAC curtain trong Preferences hoặc sai kích thước");
    }

    pre_role_switch = role_switch;
  }
}

void OnGatewayPairCurtain(void) {
  // uint8_t macRead[6];

  log_debug("Yêu cầu curtain ghép gateway\n");
  role_switch = GATEWAY_DEVICE_PRE_PAIR_CURTAIN;
  led_solid = false;
  RF_Refresh_work();
  //	set_RF_pair_state(0);
  //	for(uint8_t i = 0; i < 12; i++)
  //	{
  //		uid_curtain_1[i] = 0xff;
  //	}
  //Todo encode message
  if (true) {
    static uint8_t mes[RF_PACKET_SIZE];
    // static uint8_t mes_len = RF_PACKET_SIZE;

    memset(g_txBuffer, 0, RF_PACKET_SIZE);
    memset(mes, 0, RF_PACKET_SIZE);

    // uint8_t value[4] = { 0 };

    //      Header
    mes[0] = 0xAA;
    mes[1] = 0x55;
    memcpy(&mes[3], uid_gateway_1, 6);

    // mes[9] = uid_curtain_1[6];
    // mes[10] = uid_curtain_1[7];
    // mes[11] = uid_curtain_1[8];
    // mes[12] = uid_curtain_1[9];
    // mes[13] = uid_curtain_1[10];
    // mes[14] = uid_curtain_1[11];

    mes[15] = MODE_GATEWAY_PAIR;

    // char stopMessageCheck[] = {0x55,0xAA,0x00,0x06,0x00,0x05,0x01,0x04,0x00,0x01,0x01,0x11};
    // for (uint8_t i = 0; i < 12; i++)
    // {
    //     /* code */
    //     mes[i+16] = stopMessageCheck[i];
    // }

    mes[2] = RF_PACKET_SIZE;

    mes[31] = getCheckSum(mes, RF_PACKET_SIZE);

    for (uint8_t i = 0; i < RF_PACKET_SIZE; i++) {
      g_txBuffer[i] = mes[i];
    }
  }

  // log_debug("Start send command\n");
  tx_num_of_mes = RQ_CURTAIN_COMMAND_SEND;
  while (tx_num_of_mes > 0)
  {
    // log_debug("tx_num_of_mes: %d\n", tx_num_of_mes);
    OnMaster();
  } 
}

void OnGatewaySendCommand(uint8_t mode, uint8_t data[])
{
//	log_debug("OnGatewaySendCommand: ");
    RF_Refresh_work();
    //Todo encode message
    if (true) {
        static uint8_t mes[RF_PACKET_SIZE];
        static uint8_t mes_len = RF_PACKET_SIZE;

        memset(g_txBuffer, 0, RF_PACKET_SIZE);
        memset(mes, 0, RF_PACKET_SIZE);
        // uint8_t value[4] = {0};

        //      Header
        mes[0] = 0xAA;
        mes[1] = 0x55;

        memcpy(&mes[3], uid_gateway_1, 6);
        memcpy(&mes[9], uid_curtain_1, 6);


        mes[15] = MODE_GATEWAY_SEND;
		if(mode == 0)
		{
			mes[15] = MODE_GATEWAY_WAKE_CURTAIN;
		}
        if(mode == MODE_REMOTE_SEND)
        {
            mes[15] = MODE_REMOTE_SEND;
        }
        else
		{
			for (uint8_t i = 0; i < 16; i++)
			{
				/* code */
				mes[i+16] = data[i];
	//			log_debug("%02X -",data[i]);
			}
		}

        mes[2] = mes_len;

        mes[31] = getCheckSum(mes, RF_PACKET_SIZE);

        memcpy(g_txBuffer, mes, RF_PACKET_SIZE);
    }
    RF_Refresh_work();
    // log_debug("Start send command\n");
    tx_num_of_mes = RQ_CURTAIN_COMMAND_SEND;
    do {
        //log_debug("...\n");
        OnMaster();
    } while (tx_num_of_mes > 0);
    // log_debug("Stop send command\n");
}

void Curtain_Send_Close_Command(void)
{
    log_debug("Curtain_Send_Raw_Command: ");
    RF_Refresh_work();

    if (true) {
    static uint8_t mes[RF_PACKET_SIZE];
    // static uint8_t mes_len = RF_PACKET_SIZE;

    memset(g_txBuffer, 0, RF_PACKET_SIZE);
    memset(mes, 0, RF_PACKET_SIZE);

    // uint8_t value[4] = { 0 };

    //      Header
    mes[0] = 0xAA;
    mes[1] = 0x55;
    memcpy(&mes[3], uid_gateway_1, 6);
    memcpy(&mes[9], uid_curtain_1, 6);
    // mes[9] = uid_curtain_1[6];
    // mes[10] = uid_curtain_1[7];
    // mes[11] = uid_curtain_1[8];
    // mes[12] = uid_curtain_1[9];
    // mes[13] = uid_curtain_1[10];
    // mes[14] = uid_curtain_1[11];

    mes[15] = MODE_GATEWAY_SEND;
    mes[16] = RQ_CURTAIN_CLOSE;
    mes[2] = RF_PACKET_SIZE;

    mes[31] = getCheckSum(mes, RF_PACKET_SIZE);

    for (uint8_t i = 0; i < RF_PACKET_SIZE; i++) {
      g_txBuffer[i] = mes[i];
    }
  }

  // log_debug("Start send command\n");
  tx_num_of_mes = RQ_CURTAIN_COMMAND_SEND;
  while (tx_num_of_mes > 0)
  {
    // log_debug("tx_num_of_mes: %d\n", tx_num_of_mes);
    OnMaster();
  } 
    
}
void Curtain_Send_Stop_Command(void)
{
    log_debug("Curtain_Send_Raw_Command: ");
    RF_Refresh_work();

    if (true) {
    static uint8_t mes[RF_PACKET_SIZE];
    // static uint8_t mes_len = RF_PACKET_SIZE;

    memset(g_txBuffer, 0, RF_PACKET_SIZE);
    memset(mes, 0, RF_PACKET_SIZE);

    // uint8_t value[4] = { 0 };

    //      Header
    mes[0] = 0xAA;
    mes[1] = 0x55;
    memcpy(&mes[3], uid_gateway_1, 6);
    memcpy(&mes[9], uid_curtain_1, 6);
    // mes[9] = uid_curtain_1[6];
    // mes[10] = uid_curtain_1[7];
    // mes[11] = uid_curtain_1[8];
    // mes[12] = uid_curtain_1[9];
    // mes[13] = uid_curtain_1[10];
    // mes[14] = uid_curtain_1[11];

    mes[15] = MODE_GATEWAY_SEND;
    mes[16] = RQ_CURTAIN_STOP;
    mes[2] = RF_PACKET_SIZE;

    mes[31] = getCheckSum(mes, RF_PACKET_SIZE);

    for (uint8_t i = 0; i < RF_PACKET_SIZE; i++) {
      g_txBuffer[i] = mes[i];
    }
  }

  // log_debug("Start send command\n");
  tx_num_of_mes = RQ_CURTAIN_COMMAND_SEND;
  while (tx_num_of_mes > 0)
  {
    // log_debug("tx_num_of_mes: %d\n", tx_num_of_mes);
    OnMaster();
  } 
    
}
void OnGatewayCheckButton(void) {
  if (button_state == BUTTON_PRESS_SINGLE) {
    log_debug("OnGatewayCheckButton: ");
    uint8_t button_hold_time = CMT2300A_GetTickCount();
    // uint32_t m_delta_time;
    if (GPIO_ReadInputDataBit(MOTOR_S1_IN_PORT, MOTOR_S1_IN_PIN) == 1) {
      while (1) {
        log_debug(".");
        // m_delta_time = CMT2300A_GetTickCount() - button_hold_time;
        if ((CMT2300A_GetTickCount() - button_hold_time > BUTTON_HOLD_5S) && (CMT2300A_GetTickCount() - button_hold_time < BUTTON_HOLD_8S)) {
          button_state = BUTTON_POWER_HOLD;
          //                    log_debug("BUTTON_POWER_HOLD\n");
          //					log_debug(".");
          //                    break;
        } else if (CMT2300A_GetTickCount() - button_hold_time > BUTTON_HOLD_8S) {
          button_state = BUTTON_RESET_HOLD;
          //                    log_debug("BUTTON_RESET_HOLD\n");
          break;
        }
        if (GPIO_ReadInputDataBit(MOTOR_S1_IN_PORT, MOTOR_S1_IN_PIN) == 0) {
          log_debug("BUTTON_POWER_HOLD RELEASE\n");
          break;
        }
      }

    } else {
      log_debug("BUTTON_PRESS_SINGLE\n");
      button_state = BUTTON_NO_PRESS;
      // printUID_DB();
    }
  }
  //    else if(button_state == BUTTON_PRESS_DOUBLE)
  //    {
  //        log_debug("BUTTON_PRESS_DOUBLE\n");
  //        button_state = BUTTON_NO_PRESS;
  //		OnGatewayPairCurtain();
  //    }
  else if (button_state == BUTTON_POWER_HOLD) {
    log_debug("BUTTON_POWER_HOLD\n");
    button_state = BUTTON_NO_PRESS;

    //		pre_role_switch = role_switch;
    //		role_switch = GATEWAY_DEVICE_PRE_PAIR_APP;
    //
    //		set_app_state(0);
    //		flash_update_app_state();
    //		mcu_reset_wifi();
    //		NVIC_SystemReset();
  } else if (button_state == BUTTON_RESET_HOLD) {
    button_state = BUTTON_NO_PRESS;
    log_debug("BUTTON_POWER_HOLD\n");

    // set_app_state(0);
    // flash_update_app_state();
    // mcu_reset_wifi();
    //
    //		set_RF_pair_state(0);
    //		for(uint8_t i = 0; i < 12; i++)
    //		{
    //			uid_curtain_1[i] = 0xff;
    //		}

    //NVIC_SystemReset();
  }
  //    else if (button_state == BUTTON_PRESS_QUADRA)
  //    {
  //        log_debug("BUTTON_PRESS_QUADRA\n");
  //        button_state = BUTTON_NO_PRESS;
  //		mcu_set_wifi_mode(0);
  //    }
  //    else if (button_state == BUTTON_PRESS_PENTA)
  //    {
  //        log_debug("BUTTON_PRESS_PENTA\n");
  //        button_state = BUTTON_NO_PRESS;
  //    }

  //     if (button_state == BUTTON_POWER_HOLD)
  //     {
  //         if(GPIO_ReadInputDataBit(MOTOR_S1_IN_PORT, MOTOR_S1_IN_PIN) == 0)
  //         {
  //             log_debug("Turn off device\n");
  //             GPIO_ResetBits(IO_3V3_CONTROL_GPIOX, IO_3V3_CONTROL_PIN);
  //         }
  //     }
}

uint8_t getCheckSum(uint8_t _mes[], uint8_t pack_len) {
  unsigned short i;
  unsigned char check_sum = 0;

  for (i = 0; i < pack_len; i++) {
    check_sum += _mes[i];
  }

  return check_sum;
}

void message_handle(uint8_t _mes[]) {
  char str[1];
  uint8_t uid_match = 0;

  uint8_t header_1 = _mes[0];
  uint8_t header_2 = _mes[1];
  uint8_t mes_len = _mes[2];
  uint8_t checksum = _mes[21];
  if (header_1 == 0xAA && header_2 == 0x55) {
    // log_debug("Header true\n");
    if (message_uid_send_check(_mes) == 1) {
      // log_debug("Message UID match\n");
      uid_match = 1;
    } else {
      if (_mes[15] == MODE_PAIR && _mes[16] == RQ_ADD_CURTAIN) {
        log_debug("=== PAIRING THÀNH CÔNG TỪ RÈM! ===\n");
        log_debug("MAC RÈM: %02X:%02X:%02X:%02X:%02X:%02X\n",
                  _mes[3], _mes[4], _mes[5], _mes[6], _mes[7], _mes[8]);

        // LƯU MAC RÈM NGAY LẬP TỨC
        memcpy(uid_curtain_1, _mes + 3, 6);
        saveBytesToPrefs("ospreydb", "curtain1mac", uid_curtain_1, 6);

        log_debug("ĐÃ LƯU MAC RÈM VÀO NVS!\n");
        role_switch = GATEWAY_DEVICE;
        led_solid = true;
        uid_match = 1;
      }
      log_debug("Message UID unknow\n");
    }
  }
  if (uid_match == 1) {
    uint8_t mode = _mes[15];
    uint8_t command = _mes[16];



    if (FALSE) {
      uint8_t value[4];
      value[0] = _mes[17];
      value[1] = _mes[18];
      value[2] = _mes[19];
      value[3] = _mes[20];
      log_debug("Raw message decode\n");

      sprintf(str, "%d", mes_len);
      log_debug("mes_len: ");
      log_debug(str);
      log_debug("\n");
      sprintf(str, "%d", checksum);
      log_debug("checksum: ");
      log_debug(str);
      log_debug("\n");

      log_debug("uid_send: ");
      for (uint8_t i = 3; i < 9; i++) {
        sprintf(str, "%d", _mes[i]);
        log_debug("/ ");
        log_debug(str);
      }
      log_debug("\n");

      log_debug("uid_receive: ");
      for (uint8_t i = 9; i < 14; i++) {
        sprintf(str, "%d", _mes[i]);
        log_debug("/ ");
        log_debug(str);
      }
      log_debug("\n");

      sprintf(str, "%d", mode);
      log_debug("mode: ");
      log_debug(str);
      log_debug("\n");
      sprintf(str, "%d", command);
      log_debug("command: ");
      log_debug(str);
      log_debug("\n");

      log_debug("value: ");
      for (uint8_t i = 0; i < 4; i++) {
        sprintf(str, "%d", value[i]);
        log_debug("/ ");
        log_debug(str);
      }
      log_debug("\n");
    }
    if (mode == MODE_CURTAIN_SEND) {
      log_debug("MODE_CURTAIN_SEND - ");
      uint8_t tail = RF_PACKET_SIZE - 2;
      uint8_t tuya_mes[15];
      //			log_debug("\nFull: ");
      //			for (uint8_t i = 16; i < RF_PACKET_SIZE-1; i++)
      //			{
      //				log_debug("%x-", _mes[i]);
      //			}
      //			log_debug("\nTail: ");
      //			for (uint8_t i = 16; i < RF_PACKET_SIZE-1; i++)
      //			{
      //				if(_mes[tail] != 0)
      //				{
      //					break;
      //				}
      //				else
      //				{
      //					log_debug("%x-", _mes[tail]);
      //					tail--;
      //				}
      //			}
      //			log_debug("\nHead: ");
      for (uint8_t i = 16; i <= tail; i++) {
        // log_debug("%x-", _mes[i]);
        tuya_mes[i-16] = _mes[i];
      }
      receive_packet(tuya_mes, 15);
      log_debug("\n");
    }
    if (mode == MODE_PAIR) {
      log_debug("MODE_PAIR - ");
      if (command == RQ_ADD_CURTAIN) {
        log_debug("RQ_ADD_CURTAIN\n");
        // memcpy(uid_curtain_1, _mes + 3, CPU_UID_SHORT);

        // saveBytesToPrefs("ospreydb", "curtain1mac", uid_curtain_1, 6);
        // // flash_update_all_uid();
        // // flash_read_all_active_value();
        // role_switch = GATEWAY_DEVICE;
        // led_solid = true;
        // // set_RF_pair_state(1);
        // // flash_update_RF_pair_state();
      }
    }
    if (mode == MODE_CURTAIN_SLEEP) {
      log_debug("MODE_CURTAIN_SLEEP - ack that curtain sleep\n");
      set_device_is_sleep(1);
    }
  }
  memset(g_rxBuffer, 0, RF_PACKET_SIZE);
}
//Compare UID_send in mes with database UID
uint8_t message_uid_send_check(uint8_t _mes[]) {
  //Todo check UID receive math with CPU UID

  uint8_t is_uid_match = 1;
  for (uint8_t i = 0; i < CPU_UID_SHORT; i++) {
    if (_mes[i + CPU_UID_SEND_OFFSET] == uid_curtain_1[i]) {
      continue;
    } else if (_mes[i + CPU_UID_SEND_OFFSET] == uid_curtain_2[i]) {
      continue;
    } else {
      is_uid_match = 0;
      break;
    }
  }

  if (is_uid_match == 1) {
    return TRUE;
  }
  return FALSE;
}


void M_Delay(uint32_t count) {
  m_system_delay_ms(200);
}

void print_role_switch(uint8_t role_switch, uint8_t _option) {
  // if (_option == 0)
  // {
  //     log_debug("role: ");
  // }
  // else
  // {
  //     log_debug(" / pre role: ");
  // }
  // switch(role_switch)
  // {
  //     case SINGLE_DEVICE:{log_debug("SINGLE_DEVICE"); break;}
  //     case SINGLE_DEVICE_PRE_PAIR_REMOTE:{log_debug(" SINGLE_DEVICE_PRE_PAIR_REMOTE"); break;}
  //     case SINGLE_DEVICE_PAIR_REMOTE:{log_debug(" SINGLE_DEVICE_PAIR_REMOTE"); break;}
  //     case PRE_MASTER_DEVICE:{log_debug(" PRE_MASTER_DEVICE"); break;}
  //     case MASTER_DEVICE:{log_debug(" MASTER_DEVICE"); break;}
  //     case PRE_SLAVE_DEVICE:{log_debug(" PRE_SLAVE_DEVICE"); break;}
  //     case SLAVE_DEVICE:{log_debug(" SLAVE_DEVICE"); break;}
  //     case SINGLE_DEVICE_LEARN:{log_debug(" SINGLE_DEVICE_LEARN"); break;}
  //     case SLAVE_DEVICE_LEARN:{log_debug(" SLAVE_DEVICE_LEARN"); break;}
  //     case SINGLE_DEVICE_PRE_PAIR_APP:{log_debug(" SINGLE_DEVICE_PRE_PAIR_APP"); break;}
  //     case REMOTE_DEVICE:{log_debug(" REMOTE_DEVICE"); break;}
  //     case REMOTE_DEVICE_PRE_PAIR:{log_debug(" REMOTE_DEVICE_PRE_PAIR"); break;}
  //     case REMOTE_DEVICE_PAIR:{log_debug(" REMOTE_DEVICE_PAIR"); break;}
  //     case REMOTE_DEVICE_PRE_TEACH:{log_debug(" REMOTE_DEVICE_PRE_TEACH"); break;}
  //     case REMOTE_DEVICE_TEACH:{log_debug(" REMOTE_DEVICE_TEACH"); break;}
  //     case PRE_DUAL_DEVICE_PAIR:{log_debug(" PRE_DUAL_DEVICE_PAIR"); break;}
  //     case GATEWAY_DEVICE:{log_debug(" GATEWAY_DEVICE"); break;}
  // }
}
void set_tuya_to_RF(uint8_t value) {
  tuya_to_RF = value;
}
uint8_t get_tuya_to_RF() {
  return tuya_to_RF;
}

void set_device_is_sleep(uint8_t value) {
  device_is_sleep = value;
}
uint8_t get_device_is_sleep() {
  return device_is_sleep;
}

void send_packet(uint8_t *payload, uint16_t data_len) {
    if (data_len + 7 > 15) {
        log_debug("Gói tin vượt quá giới hạn 15 byte\n");
        return;
    }

    uint8_t full_packet[15] = {0};

    // Header
    full_packet[0] = 0x55;
    full_packet[1] = 0xAA;
    full_packet[2] = 0x00;        // Version
    full_packet[3] = 0x06;        // Command: control
    full_packet[4] = (data_len >> 8) & 0xFF;
    full_packet[5] = data_len & 0xFF;

    // Copy payload
    memcpy(&full_packet[6], payload, data_len);

    // Tính checksum: cộng toàn bộ từ byte 0 đến byte cuối của payload
    uint16_t sum = 0;
    for (int i = 0; i < 6 + data_len; ++i) {
        sum += full_packet[i];
    }

    full_packet[6 + data_len] = (uint8_t)(sum % 256);  // modulo 256

    // Gửi toàn bộ 15 byte
    // uart_send_bytes(full_packet, 15);
    OnGatewaySendCommand(MODE_GATEWAY_SEND, full_packet);
}

// Gửi DPS kiểu bool (1 byte)
void send_dps_bool(uint8_t dps_id, uint8_t value)
{
    uint8_t payload[5] =
    {
        dps_id,        // DPS ID
        0x01,          // Type: bool
        0x00, 0x01,    // Data length
        value ? 0x01 : 0x00
    };
    send_packet(payload, 5);
}

// Gửi DPS kiểu value (4 byte int)
void send_dps_value(uint8_t dps_id, uint32_t value)
{
    uint8_t payload[9] =
    {
        dps_id,
        0x02,          // Type: value
        0x00, 0x04,    // Length = 4
        (value >> 24) & 0xFF,
        (value >> 16) & 0xFF,
        (value >> 8) & 0xFF,
        value & 0xFF
    };
    send_packet(payload, 9);
}

// Gửi DPS kiểu enum (1 byte)
void send_dps_enum(uint8_t dps_id, uint8_t enum_val)
{
    uint8_t payload[5] =
    {
        dps_id,
        0x04,          // Type: enum
        0x00, 0x01,
        enum_val
    };
    send_packet(payload, 5);
}

// Gửi DPS kiểu string
void send_dps_string(uint8_t dps_id, const char *str)
{
    uint8_t len = strlen(str);
    if (len > 8 - 5)
    {  // 5 byte metadata
        log_debug("string to long, max 8 byte\n");
        return;
    }

    uint8_t payload[13];  // tối đa
    payload[0] = dps_id;
    payload[1] = 0x03;               // Type: string
    payload[2] = 0x00;
    payload[3] = len;
    memcpy(&payload[4], str, len);

    send_packet(payload, 4 + len);
}
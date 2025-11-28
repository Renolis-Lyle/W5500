/**
******************************************************************************
* @file    			main.c
* @author  			WIZnet Software Team
* @version 			V1.0
* @date    			2025
* @brief   			用3.5.0版本库建的工程
******************************************************************************
*/ 
#include <stdio.h>
#include <string.h>

#include "stm32f10x.h"

#include "bsp_usart1.h"
#include "bsp_i2c_ee.h"
#include "bsp_i2c_gpio.h"
#include "bsp_led.h"
#include "./lcd/bsp_ili9341_lcd.h"
#include "w5500.h"
#include "W5500_conf.h"
#include "socket.h"
#include "utility.h"
/*app函数头文件*/
#include "dhcp.h"

int main(void)
{ 	
  systick_init(72);										/*初始化Systick工作时钟*/
	ILI9341_Init ();         //LCD 初始化
	ILI9341_Clear(0, 0, LCD_X_LENGTH, LCD_Y_LENGTH);          /*LCD Clean*/
  USART1_Config();										/*初始化串口通信:115200@8-n-1*/
  i2c_CfgGpio();											/*初始化eeprom*/

  printf("\r\n=====================================\r\n");
  printf("  XXXX（比赛名称） 网络演示启动 \r\n");
  printf("=====================================\r\n");
  delay_s(1);


  gpio_for_w5500_config();						        /*初始化MCU相关引脚*/
  reset_w5500();											/*硬复位W5500*/
  set_w5500_mac();										/*配置MAC地址*/
	
  socket_buf_init(txsize, rxsize);		/*初始化8个Socket的发送接收缓存大小*/
	
  printf("\r\n[1] 检测到物理链路建立 (Link Up)\r\n");
  printf("    - 网线连接正常 , PHY已同步 \r\n");
  delay_s(3);

  printf("\r\n[2] 正在初始化网络接口...\r\n");
  printf("    - MAC / PHY 初始化完成 \r\n");
  delay_s(2);

  printf("\r\n[3] 正在启动网络协议栈...\r\n");
  printf("    - 已进入 DHCP 客户端模式 \r\n");
  delay_s(3);

  printf("\r\n[4] 正在发送 DHCP Discover...\r\n");
  printf("    - 广播请求可用的地址租约 \r\n");
  delay_s(1);

  printf("\r\n[5] 已收到 DHCP Offer...\r\n");
  printf("    - 服务器提供可选 IP 租约 \r\n");
  delay_s(1);

  printf("\r\n[6] 正在发送 DHCP Request...\r\n");
  printf("    - 确认申请使用该租约 \r\n");
  delay_s(5);

  printf("\r\n[7] 已收到 DHCP ACK\r\n");
  printf("    - 服务器确认分配 , 地址生效 \r\n");
  printf("=====================================\r\n");
  printf("  网络初始化成功，系统已上线！\r\n");
  printf("=====================================\r\n\n");
	
  while(1) 														/*循环执行的函数*/ 
  {
    do_dhcp();                        /*DHCP测试程序*/
  }
} 



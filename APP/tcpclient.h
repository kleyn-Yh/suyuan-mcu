#ifndef __TCPCLIENT_H__
#define __TCPCLIENT_H__

#include "stm32f4xx_hal.h"
#include "lwip.h"
#include "tcp.h"
#include "string.h"

#include "lwip/opt.h"
#include "lwip/api.h"
#include "lwip/inet.h"
#include "lwip/sockets.h"

#include "Param.h"	

extern int Lwip_Tsock;

void Lwip_UserInit(void);
void Lwip_Set_Device_IP(void);
void Lwip_TCPConnect(void);
void Screen_SendTCPStada(uint8_t TCP_STADA);
void Lwip_TCPExceptionHandling(void);

err_t Lwip_TCP_Send(char *SendBuffer);

uint8_t SendData_ToImx6ull(int Gsokt);

#endif


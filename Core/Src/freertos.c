/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "ad7606.h"
#include "tcpclient.h"
#include "iwdg.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
osThreadId mainTaskHandle;
osThreadId tcpTaskHandle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
uint16_t mainTask1,TcpTask2;
/* USER CODE END FunctionPrototypes */

void MainTask(void const * argument);
void TcpTask(void const * argument);

extern void MX_LWIP_Init(void);
void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* GetIdleTaskMemory prototype (linked to static allocation support) */
void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize );

/* USER CODE BEGIN GET_IDLE_TASK_MEMORY */
static StaticTask_t xIdleTaskTCBBuffer;
static StackType_t xIdleStack[configMINIMAL_STACK_SIZE];

void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
{
  *ppxIdleTaskTCBBuffer = &xIdleTaskTCBBuffer;
  *ppxIdleTaskStackBuffer = &xIdleStack[0];
  *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
  /* place for user code */
}
/* USER CODE END GET_IDLE_TASK_MEMORY */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of mainTask */
  osThreadDef(mainTask, MainTask, osPriorityRealtime, 0, 1024);
  mainTaskHandle = osThreadCreate(osThread(mainTask), NULL);

  /* definition and creation of tcpTask */
  osThreadDef(tcpTask, TcpTask, osPriorityRealtime, 0, 1024);
  tcpTaskHandle = osThreadCreate(osThread(tcpTask), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

}

/* USER CODE BEGIN Header_MainTask */
/**
  * @brief  Function implementing the mainTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_MainTask */
void MainTask(void const * argument)
{
  /* init code for LWIP */
  MX_LWIP_Init();
  /* USER CODE BEGIN MainTask */
	
  /*LWIP初始化*/
  Lwip_UserInit();

  /* Infinite loop */
  static uint8_t offline_count = 0; 
  for(;;)
  {
	mainTask1 = uxTaskGetStackHighWaterMark(mainTaskHandle);
	TcpTask2 = uxTaskGetStackHighWaterMark(tcpTaskHandle);
	  
	/*TCP连接异常恢复*/
	Lwip_TCPExceptionHandling();
    osDelay(5000);
	if(strParam.LWIP.TCPStada)
	{
		offline_count++;
		if(offline_count > 200)//如果网络一直卡死则重启设备
		{
			offline_count = 0;
			__set_FAULTMASK(1);
			NVIC_SystemReset();
		}
	}
	else
	{
		offline_count = 0;
	}
  }
  /* USER CODE END MainTask */
}

/* USER CODE BEGIN Header_TcpTask */
/**
* @brief Function implementing the tcpTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_TcpTask */
//带通滤波器：1000 1500 3000 4000   60  1 80
//int BL = 65;
//float B[65] = {
//  -0.003440822707,-0.003985906951,-0.002150097862, 0.003965188749,  0.01283034775,
//      0.019833453,  0.01927415282, 0.007998890243, -0.01151774358, -0.03107402287,
//   -0.04049629718, -0.03352164477, -0.01223668735,   0.0131585598,  0.02978610992,
//    0.02977551147,  0.01539531443,-0.001948165125,-0.008716975339, 0.001900261734,
//    0.02484205365,   0.0452449657,  0.04680336639,  0.02154449373, -0.02468744852,
//   -0.07420977205,  -0.1056840569,   -0.103987366, -0.06675982475,-0.005013428628,
//    0.06160710379,   0.1120798439,   0.1308061182,   0.1120798439,  0.06160710379,
//  -0.005013428628, -0.06675982475,   -0.103987366,  -0.1056840569, -0.07420977205,
//   -0.02468744852,  0.02154449373,  0.04680336639,   0.0452449657,  0.02484205365,
//   0.001900261734,-0.008716975339,-0.001948165125,  0.01539531443,  0.02977551147,
//    0.02978610992,   0.0131585598, -0.01223668735, -0.03352164477, -0.04049629718,
//   -0.03107402287, -0.01151774358, 0.007998890243,  0.01927415282,    0.019833453,
//    0.01283034775, 0.003965188749,-0.002150097862,-0.003985906951,-0.003440822707
//};
//float inBuf[DATA_LENGTH], outBuf[DATA_LENGTH];
void TcpTask(void const * argument)
{
  /* USER CODE BEGIN TcpTask */

  /* Infinite loop */
  for(;;)
  {
	if((strParam.LWIP.TCPStada != 0)||(strParam.LWIP.TCPSendFunStada != 0))//网络异常
	{
		osDelay(10);
		continue;
	}
	if(AD7606_FifoFull() == 1)
	{
		for(uint16_t chan=0; chan<MIC_NUM; chan++)
		{
			for(uint16_t i=0; i < DATA_LENGTH ; i++)
			{
				stSignalData.M_Buf[2*(i*16+chan)] = (uint8_t)((g_tAdcFifo.sBuf[i*16 + chan])>> 8);
				stSignalData.M_Buf[2*(i*16+chan) + 1] = (uint8_t)g_tAdcFifo.sBuf[i*16 + chan];
			}
		}
		g_tAdcFifo.usWrite = 0;
		g_tAdcFifo.usCount = 0;
		g_tAdcFifo.ucFull = 0;
		
		if(1 == SendData_ToImx6ull(Lwip_Tsock))
		{
			strParam.LWIP.TCPSendFunStada=1;
		}
	}
  }
  /* USER CODE END TcpTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

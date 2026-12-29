/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "main.h"
#include "lwip.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lwip/udp.h"
#include "transport_udp.h"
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

/* USER CODE BEGIN PV */
extern struct netif gnetif; // main network interface struct
static uint32_t phy_addr;
static transport_t udp;
static frame_parser_t parser;
static uint8_t parser_buf[64];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
// callback function for the frame parser, called when a complete frame is received
static void on_frame(const uint8_t *payload, uint8_t len, void *user) {
  uint8_t out[sizeof(parser_buf) + 3];
  size_t n = frame_encode(payload, len, out, sizeof(out));

  transport_write_all(user, out, n);
}

// we ask every mdio address 4 its id, lan8720 says 0x0007
// it finds and saves the phy address in phy_addr
static void phy_find(void) {
  uint32_t id = 0;

  // HAL_ETH_ReadPHYRegister returns HAL_OK when the mdio read is done, even 4 an empty address
  // it also saves the value of the register in id, so we can check if it is 0x0007
  for (phy_addr = 0; phy_addr < 32; phy_addr++) {
    if (HAL_ETH_ReadPHYRegister(&heth, phy_addr, 2, &id) == HAL_OK && id == 0x0007) {
      return;
    }
  }

  Error_Handler();
}

// we poll the link status of the phy, and if it changes we update the mac config and start/stop the eth peripheral
static void link_poll(void) {
  ETH_MACConfigTypeDef mac;
  uint32_t bsr = 0;
  uint32_t scsr = 0;

  // reg 1 bit 2 -> link is up, where bsr is the basic status register of the phy
  HAL_ETH_ReadPHYRegister(&heth, phy_addr, 1, &bsr);
  // 0x0004=0x4=0x00000004 in hex, in bin it stands for 
  // 0000 0000 0000 0100, nd we always take just the last 0100
  uint8_t up = (bsr & 0x0004) != 0; // (bsr & 0x0004) where & op returns 0 if bit 2 is 0, and 4 if bit 2 is 1

  // up is 1/0 & netif_is_link_up returns 1/0
  if (up == netif_is_link_up(&gnetif)) {
    return;
  }
  if (!up) {
    HAL_ETH_Stop(&heth);
    netif_set_link_down(&gnetif);
    return;
  }

  // reg 31 what autonegotiation agreed on, mac has 2 match it
  // scsr is the status control register of the phy
  HAL_ETH_ReadPHYRegister(&heth, phy_addr, 31, &scsr);
  HAL_ETH_GetMACConfig(&heth, &mac); // get current mac config, we change it below based on scsr, where mac stands for media access control
  mac.Speed = (scsr & 0x0008) ? ETH_SPEED_100M : ETH_SPEED_10M; // bit 3 is speed, 1=100M, 0=10M
  mac.DuplexMode = (scsr & 0x0010) ? ETH_FULLDUPLEX_MODE : ETH_HALFDUPLEX_MODE; // bit 4 is duplex, 1=full, 0=half
  HAL_ETH_SetMACConfig(&heth, &mac); // set mac config based on scsr
  HAL_ETH_Start(&heth);
  netif_set_link_up(&gnetif);
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_LWIP_Init();
  /* USER CODE BEGIN 2 */
  ip4_addr_t ip, netmask, gw;
  IP4_ADDR(&ip, 192, 168, 50, 10); // set the IP address of the device
  IP4_ADDR(&netmask, 255, 255, 255, 0); // set the subnet mask of the device
  IP4_ADDR(&gw, 0, 0, 0, 0); // set the gateway address of the device
  dhcp_stop(&gnetif); // stop dhcp, we are using static ip
  netif_set_addr(&gnetif, &ip, &netmask, &gw); // set the ip, mask and gateway of the network interface
  phy_find(); // find the phy address of the lan8720
  transport_udp_init(&udp, 7);
  frame_parser_init(&parser, parser_buf, sizeof(parser_buf), on_frame, &udp);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    MX_LWIP_Process(); // process the lwip stack
    link_poll(); // poll the link status of the phy for changes

    uint8_t byte;

    // read bytes from the UDP transport and feed them to the frame parser
    while (udp.read(udp.ctx, &byte, 1) > 0) {
      frame_parser_feed(&parser, byte);
    }
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

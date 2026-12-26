#include "main.h"

void SystemClock_Config(void);
static void MX_GPIO_Init(void);

int time_counter = 0;
uint32_t LED0_Period_Flag =500;
uint32_t LED1_Period_Flag =100;

uint32_t LED0_LastTick_Flag = 0;
uint32_t LED1_LastTick_Flag = 0;

int main(void)
{

  HAL_Init();//初始化 HAL 库

  SystemClock_Config();//初始化时钟


  MX_GPIO_Init();//初始化 GPIO

  /*
   *LED Blink Type A
   *LED running 1ms faster each loop
   */
  // time_counter = 1000;
  // while (1){
  //   if (time_counter>0) {
  //     /* USER CODE END WHILE */
  //     HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0|GPIO_PIN_1, GPIO_PIN_RESET);
  //     HAL_Delay(time_counter-- );
  //     HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0|GPIO_PIN_1, GPIO_PIN_SET);
  //     HAL_Delay(time_counter--);
  //   }
  //   else {
  //     time_counter = 1000;
  //   }
  //
  // }

  /*
   *LED Blink Type B
   * Mutually exclusive light a LED
   */
  while (1) {
    HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_SET);
    HAL_Delay(1000);
    HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_SET);
    HAL_Delay(1000);
  }

  /*
   *LED Blink Type C
   *Asymmetric Flicker LED
   */
  // while (1) {
  //   HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
  //   HAL_Delay(100);
  //   HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);
  //   HAL_Delay(900);
  //
  //   HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
  //   HAL_Delay(500);
  //   HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);
  //   HAL_Delay(500);
  // }

  /*
   *LED Blink Type D
   *Non-blocking timer logic
   */
  // while (1) {
  //   if (HAL_GetTick()-LED0_LastTick_Flag>=LED0_Period_Flag) {
  //     LED0_LastTick_Flag = HAL_GetTick();
  //     HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);
  //   }
  //   if (HAL_GetTick()-LED1_LastTick_Flag>=LED1_Period_Flag) {
  //     LED1_LastTick_Flag = HAL_GetTick();
  //     HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_1);
  //   }
  // }
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK|RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0|GPIO_PIN_1, GPIO_PIN_SET);

  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

}

void Error_Handler(void)
{

  __disable_irq();
  while (1)
  {
  }

}
#ifdef USE_FULL_ASSERT

void assert_failed(uint8_t *file, uint32_t line)
{

}
#endif

/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body - I2C Display Demo
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
// Animation timing
#define ANIMATION_DELAY_MS    800
#define TEXT_DELAY_MS         3000
#define SCROLL_DELAY_MS       100
#define WAVE_DELAY_MS         150

// Display modes
#define MODE_WELCOME          0
#define MODE_MESSAGES         1
#define MODE_ANIMATION        2
#define MODE_WAVE             3
#define MODE_PROGRESS         4
#define MODE_COUNTDOWN        5
#define MODE_MAX              6

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c2;

/* USER CODE BEGIN PV */
// Display state variables
uint8_t current_mode = MODE_WELCOME;
uint8_t animation_frame = 0;
uint32_t last_mode_change = 0;
uint8_t progress_value = 0;
uint8_t countdown_value = 10;

// Fun messages to display
const char* fun_messages[] = {
    "Hello STM32!",
    "I2C is Awesome!",
    "Learning is Fun!",
    "Code & Create!",
    "STM32 + I2C = Love!",
    "Embedded World!",
    "Let's Code!",
    "Innovation Time!",
    "Tech is Cool!",
    "Future is Now!",
    "Hello World!",
    "I2C Master!",
    "Display Demo!",
    "STM32 Rocks!",
    "Embedded Fun!"
};

const uint8_t message_count = sizeof(fun_messages) / sizeof(fun_messages[0]);
uint8_t current_message = 0;

// Wave animation data
uint8_t wave_positions[8] = {0, 8, 16, 24, 32, 40, 48, 56};
uint8_t wave_heights[8] = {4, 8, 12, 16, 12, 8, 4, 2};

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C2_Init(void);
/* USER CODE BEGIN PFP */
// Display demo functions
void Display_ShowWelcome(void);
void Display_ShowMessages(void);
void Display_ShowAnimation(void);
void Display_ShowWave(void);
void Display_ShowProgress(void);
void Display_ShowCountdown(void);
void Display_ChangeMode(void);

// Utility functions
void Display_Delay(uint32_t ms);
void Display_CreateWavePattern(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/**
 * @brief Show welcome screen
 */
void Display_ShowWelcome(void)
{
    Display_Clear();
    
    // Show title
    Display_WriteStringCentered(0, "I2C Display Demo", true);
    Display_WriteStringCentered(20, "STM32 + I2C", false);
    Display_WriteStringCentered(32, "Welcome!", false);
    Display_WriteStringCentered(48, "Press any key...", false);
    
    Display_Update();
}

/**
 * @brief Show rotating messages
 */
void Display_ShowMessages(void)
{
    Display_Clear();
    
    // Show current message
    Display_WriteStringCentered(8, fun_messages[current_message], true);
    Display_WriteStringCentered(32, "Message", false);
    
    char count_str[16];
    sprintf(count_str, "%d/%d", current_message + 1, message_count);
    Display_WriteStringCentered(48, count_str, false);
    
    Display_Update();
    
    // Move to next message
    current_message = (current_message + 1) % message_count;
}

/**
 * @brief Show animated patterns
 */
void Display_ShowAnimation(void)
{
    Display_Clear();
    
    // Show different patterns based on frame
    uint8_t pattern_index = animation_frame % 6;
    
    // Draw pattern in center
    for (uint8_t y = 0; y < 8; y++) {
        for (uint8_t x = 0; x < 8; x++) {
            uint8_t x_pos = 60 + x;
            uint8_t y_pos = 28 + y;
            
            bool pixel_on = false;
            switch (pattern_index) {
                case 0: // Checkerboard
                    pixel_on = ((x + y) % 2) == 0;
                    break;
                case 1: // Horizontal lines
                    pixel_on = (y % 2) == 0;
                    break;
                case 2: // Vertical lines
                    pixel_on = (x % 2) == 0;
                    break;
                case 3: // Diagonal
                    pixel_on = (x == y);
                    break;
                case 4: // Cross
                    pixel_on = (x == 3) || (y == 3);
                    break;
                case 5: // Border
                    pixel_on = (x == 0) || (x == 7) || (y == 0) || (y == 7);
                    break;
            }
            
            Display_SetPixel(x_pos, y_pos, pixel_on);
        }
    }
    
    // Show frame info
    char frame_str[16];
    sprintf(frame_str, "Frame: %d", animation_frame + 1);
    Display_WriteStringCentered(48, frame_str, false);
    
    Display_Update();
    animation_frame++;
}

/**
 * @brief Show wave animation
 */
void Display_ShowWave(void)
{
    Display_Clear();
    
    // Create wave pattern
    Display_CreateWavePattern();
    
    // Draw wave
    for (uint8_t i = 0; i < 8; i++) {
        uint8_t x = wave_positions[i];
        uint8_t height = wave_heights[i];
        
        // Draw wave column
        for (uint8_t y = 0; y < height; y++) {
            Display_SetPixel(x, 32 + y, true);
            Display_SetPixel(x, 32 - y, true);
        }
    }
    
    // Show wave info
    Display_WriteStringCentered(48, "Wave Animation", false);
    
    Display_Update();
    
    // Animate wave
    for (uint8_t i = 0; i < 8; i++) {
        wave_positions[i] = (wave_positions[i] + 1) % 128;
    }
}

/**
 * @brief Show progress bar
 */
void Display_ShowProgress(void)
{
    Display_Clear();
    
    // Show title
    Display_WriteStringCentered(0, "Progress Bar", true);
    
    // Draw progress bar
    uint8_t bar_width = 100;
    uint8_t bar_height = 8;
    uint8_t bar_x = (128 - bar_width) / 2;
    uint8_t bar_y = 32;
    
    // Draw border
    for (uint8_t x = 0; x < bar_width; x++) {
        Display_SetPixel(bar_x + x, bar_y, true);
        Display_SetPixel(bar_x + x, bar_y + bar_height - 1, true);
    }
    for (uint8_t y = 0; y < bar_height; y++) {
        Display_SetPixel(bar_x, bar_y + y, true);
        Display_SetPixel(bar_x + bar_width - 1, bar_y + y, true);
    }
    
    // Fill progress
    uint8_t fill_width = (progress_value * bar_width) / 100;
    for (uint8_t x = 0; x < fill_width; x++) {
        for (uint8_t y = 1; y < bar_height - 1; y++) {
            Display_SetPixel(bar_x + x, bar_y + y, true);
        }
    }
    
    // Show percentage
    char percent_str[16];
    sprintf(percent_str, "%d%%", progress_value);
    Display_WriteStringCentered(48, percent_str, false);
    
    Display_Update();
    
    // Update progress
    progress_value = (progress_value + 5) % 101;
}

/**
 * @brief Show countdown
 */
void Display_ShowCountdown(void)
{
    Display_Clear();
    
    // Show title
    Display_WriteStringCentered(0, "Countdown", true);
    
    // Show countdown number
    char count_str[16];
    sprintf(count_str, "%d", countdown_value);
    Display_WriteStringCentered(24, count_str, true);
    
    // Show status
    if (countdown_value > 0) {
        Display_WriteStringCentered(48, "Get Ready!", false);
    } else {
        Display_WriteStringCentered(48, "Go!", false);
    }
    
    Display_Update();
    
    // Update countdown
    if (countdown_value > 0) {
        countdown_value--;
    } else {
        countdown_value = 10; // Reset
    }
}

/**
 * @brief Change display mode
 */
void Display_ChangeMode(void)
{
    current_mode = (current_mode + 1) % MODE_MAX;
    last_mode_change = HAL_GetTick();
}

/**
 * @brief Create wave pattern
 */
void Display_CreateWavePattern(void)
{
    // Update wave heights for animation
    for (uint8_t i = 0; i < 8; i++) {
        wave_heights[i] = 4 + (wave_heights[i] + 1) % 13;
    }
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
  MX_I2C2_Init();
  /* USER CODE BEGIN 2 */

  // 简单测试：尝试与显示屏通信
  if (HAL_I2C_IsDeviceReady(&hi2c2, 0x3C << 1, 3, 1000) == HAL_OK) {
      // 成功：点亮LED
      HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
  } else {
      // 失败：LED保持熄灭
      HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
  }

  // Initialize display
  if (Display_Init()) {
      // Display welcome message
      Display_ShowWelcome();
      Display_Delay(3000);
      
      // Start animation
      Display_StartAnimation();
      Display_SetAnimationSpeed(ANIMATION_DELAY_MS);
      
  } else {
      // If display not found, just continue
      // This allows the program to run even without display
  }
  
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    
    if (Display_IsReady()) {
        // Check if it's time to change mode
        if ((HAL_GetTick() - last_mode_change) > 8000) { // 8 seconds per mode
            Display_ChangeMode();
        }
        
        // Display current mode
        switch (current_mode) {
            case MODE_WELCOME:
                Display_ShowWelcome();
                Display_Delay(2000);
                break;
                
            case MODE_MESSAGES:
                Display_ShowMessages();
                Display_Delay(TEXT_DELAY_MS);
                break;
                
            case MODE_ANIMATION:
                Display_ShowAnimation();
                Display_Delay(ANIMATION_DELAY_MS);
                break;
                
            case MODE_WAVE:
                Display_ShowWave();
                Display_Delay(WAVE_DELAY_MS);
                break;
                
            case MODE_PROGRESS:
                Display_ShowProgress();
                Display_Delay(200);
                break;
                
            case MODE_COUNTDOWN:
                Display_ShowCountdown();
                Display_Delay(1000);
                break;
                
            default:
                current_mode = MODE_WELCOME;
                break;
        }
        
    } else {
        // If no display, just add a small delay
        Display_Delay(1000);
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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C2_Init(void)
{

  /* USER CODE BEGIN I2C2_Init 0 */

  /* USER CODE END I2C2_Init 0 */

  /* USER CODE BEGIN I2C2_Init 1 */

  /* USER CODE END I2C2_Init 1 */
  hi2c2.Instance = I2C2;
  hi2c2.Init.ClockSpeed = 400000;
  hi2c2.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c2.Init.OwnAddress1 = 0;
  hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c2.Init.OwnAddress2 = 0;
  hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C2_Init 2 */

  /* USER CODE END I2C2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);

  /*Configure GPIO pin : PC13 */
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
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

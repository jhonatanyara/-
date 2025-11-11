/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "led_driver.h"
#include "ring_buffer.h"
#include "keypad_driver.h"
#include <stdio.h>
#include <string.h>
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
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
led_handle_t led1 = { .port = GPIOA, .pin = GPIO_PIN_5 }; // LD2 en NUCLEO-L476RG

// define Led handle_t led_ext = { .port = GPIOA, .pin = LED_EXT_Pin }; // LED_EXT en NUCLEO-L476RG
led_handle_t led_door = { .port = LED_EXT_GPIO_Port, .pin = LED_EXT_Pin }; // LED externo

/* UART2 RX buffer and ring buffer */
#define UART2_RX_LEN 16
uint8_t uart2_rx_buffer[UART2_RX_LEN];
ring_buffer_t uart2_rx_rb;
uint8_t uart2_rx_data; // Variable to hold received data

/* Keypad configuration */
keypad_handle_t keypad = {// Estructura de configuración del keypad
    .row_ports = {KEYPAD_R1_GPIO_Port, KEYPAD_R2_GPIO_Port, KEYPAD_R3_GPIO_Port, KEYPAD_R4_GPIO_Port},//,rows ports se refiere a los puertos GPIO asociados a las filas del teclado matricial.
    .row_pins  = {KEYPAD_R1_Pin, KEYPAD_R2_Pin, KEYPAD_R3_Pin, KEYPAD_R4_Pin},// rows pins se refiere a los pines específicos dentro de esos puertos GPIO que están conectados a las filas del teclado.
    .col_ports = {KEYPAD_C1_GPIO_Port, KEYPAD_C2_GPIO_Port, KEYPAD_C3_GPIO_Port, KEYPAD_C4_GPIO_Port},// col ports se refiere a los puertos GPIO asociados a las columnas del teclado matricial.
    .col_pins  = {KEYPAD_C1_Pin, KEYPAD_C2_Pin, KEYPAD_C3_Pin, KEYPAD_C4_Pin}// col pins se refiere a los pines específicos dentro de esos puertos GPIO que están conectados a las columnas del teclado.
};

#define KEYPAD_BUFFER_LEN 16 // Tamaño del buffer para almacenar las teclas presionadas
uint8_t keypad_buffer[KEYPAD_BUFFER_LEN];
ring_buffer_t keypad_rb;

//DEFINIR VARIABLES DE ACCESO
#define ACCESS_CODE "1234" // Código de acceso a la puerta es "1234"
#define ACCESS_CODE_LEN 4 // Longitud del código de acceso


char access_buffer[ACCESS_CODE_LEN + 1] = {0};// Buffer para almacenar el código ingresado
uint8_t access_index = 0;// Índice para el buffer de acceso
uint8_t access_granted = 0;// Bandera para indicar si el acceso ha sido concedido

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);// Configura el reloj del sistema.
static void MX_GPIO_Init(void);// Inicializa los pines GPIO.
static void MX_USART2_UART_Init(void);// Inicializa el periférico UART2.
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)// Callback de recepción completa de UART, en pocas palabras se encarga de manejar los datos recibidos por UART2.
{
    if (huart->Instance == USART2) {
      HAL_UART_Receive_IT(&huart2, &uart2_rx_data, 1);
      ring_buffer_write(&uart2_rx_rb, uart2_rx_data);
    }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {// Callback de interrupción EXTI para las columnas del keypad
    char key = keypad_scan(&keypad, GPIO_Pin);
    if (key != '\0') {
        ring_buffer_write(&keypad_rb,  (uint8_t)key);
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
  HAL_Init();// su funcion es inicializar la biblioteca HAL (Hardware Abstraction Layer) de STMicroelectronics y configurar el sistema de temporización (Systick) del microcontrolador.

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();// Configura el reloj del sistema.

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();// Inicializa los pines GPIO.
  MX_USART2_UART_Init();// Inicializa el periférico UART2.
  /* USER CODE BEGIN 2 */
  led_init(&led1);// Inicializa el LED interno
  led_init(&led_door); // Inicializa el LED externo

  // Initialize the ring buffer for UART2 RX
  ring_buffer_init(&uart2_rx_rb, uart2_rx_buffer, UART2_RX_LEN); //direccion de Rb, tamaño del buffer
  HAL_UART_Receive_IT(&huart2, &uart2_rx_data, 1);// Start UART2 reception in interrupt mode

  //ring_buffer_write(&uart2_rx_rb, 'H'); // Example of writing to the ring buffer
  //ring_buffer_write(&uart2_rx_rb, 'e');
  //ring_buffer_write(&uart2_rx_rb, 'l');
  //ring_buffer_write(&uart2_rx_rb, 'l');
  //ring_buffer_write(&uart2_rx_rb, 'o'); // Fill the buffer with some data
  //ring_buffer_write(&uart2_rx_rb, ' '); // Add a space
  //ring_buffer_write(&uart2_rx_rb, 'W');
  //ring_buffer_write(&uart2_rx_rb, 'o');
  //ring_buffer_write(&uart2_rx_rb, 'r');
  //ring_buffer_write(&uart2_rx_rb, 'l');
  //ring_buffer_write(&uart2_rx_rb, 'd'); // Add more data to the buffer
  //ring_buffer_write(&uart2_rx_rb, '!'); // Add an exclamation mark
  //ring_buffer_write(&uart2_rx_rb, '1'); // Add an exclamation mark
  //ring_buffer_write(&uart2_rx_rb, '2'); // Add an exclamation mark
  //ring_buffer_write(&uart2_rx_rb, '3'); // Add an exclamation mark
  //ring_buffer_write(&uart2_rx_rb, '4'); // Add an exclamation mark
  //ring_buffer_write(&uart2_rx_rb, '5'); // Add an exclamation mark
  
  // Now the ring buffer contains "Hello World!" and is ready to be read


  // Initialize the ring buffer for keypad
  ring_buffer_init(&keypad_rb, keypad_buffer, KEYPAD_BUFFER_LEN);// Inicializa el buffer circular para el teclado
  keypad_init(&keypad); // Inicializa el teclado
  printf("Sistema listo. Esperando pulsaciones del teclado...\r\n");
  
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)//
  {
    // Solo alterna los LEDs si el acceso NO ha sido concedido
    if (!access_granted) {
        led_toggle(&led1);
        led_toggle(&led_door);
        HAL_Delay(500);
    } else {
        // Si el acceso fue concedido, asegúrate de que los LEDs estén encendidos
        led_on(&led1);
        led_on(&led_door);
        HAL_Delay(50); // Pequeño delay opcional para evitar sobrecarga de CPU
    }

    //KEYPAD
    uint8_t key_from_buffer;// Variable para almacenar la tecla leída del buffer
    if (ring_buffer_read(&keypad_rb, &key_from_buffer)) {
        printf("Tecla presionada: %c\r\n", (char)key_from_buffer);

        if (!access_granted) {
            access_buffer[access_index++] = (char)key_from_buffer;

            if (access_index == ACCESS_CODE_LEN) {
                access_buffer[ACCESS_CODE_LEN] = '\0'; // Null-terminate

                if (strcmp(access_buffer, ACCESS_CODE) == 0) {
                    printf("Acceso concedido\r\n");
                    access_granted = 1;
                    led_on(&led1);
                    led_on(&led_door);
                } else {
                    printf("Acceso denegado\r\n");
                    // Parpadea los LEDs para indicar error
                    for (int i = 0; i < 4; i++) {
                        led_on(&led1);
                        led_on(&led_door);
                        HAL_Delay(150);
                        led_off(&led1);
                        led_off(&led_door);
                        HAL_Delay(150);
                    }
                    access_granted = 0;
                    led_off(&led1);
                    led_off(&led_door);
                }
                access_index = 0; // Reinicia para el próximo intento
            }
        }
    }

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)// Configura el reloj del sistema.
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};// Estructura para configurar los osciladores del sistema
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};// Estructura para configurar los relojes del sistema

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)// Inicializa el periférico UART2.
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 *///este segmento configura los parámetros de la comunicación UART2, como la velocidad en baudios, la longitud de palabra, los bits de parada, la paridad, el modo de operación, el control de flujo y otras características avanzadas.
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)// Inicializa los pines GPIO.
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, LD2_Pin|LED_EXT_Pin|KEYPAD_R1_Pin, GPIO_PIN_RESET);// Establece el nivel de salida inicial de los pines LD2, LED_EXT y KEYPAD_R1 en bajo (RESET).

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, KEYPAD_R2_Pin|KEYPAD_R4_Pin|KEYPAD_R3_Pin, GPIO_PIN_RESET);// Establece el nivel de salida inicial de los pines KEYPAD_R2, KEYPAD_R4 y KEYPAD_R3 en bajo (RESET).

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LD2_Pin LED_EXT_Pin KEYPAD_R1_Pin */
  GPIO_InitStruct.Pin = LD2_Pin|LED_EXT_Pin|KEYPAD_R1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : KEYPAD_C1_Pin *///lo pines de configuración de las columnas del teclado matricial (keypad) se configuran como entradas con interrupción en flanco de bajada y con resistencia de pull-up.
  GPIO_InitStruct.Pin = KEYPAD_C1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(KEYPAD_C1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : KEYPAD_C4_Pin *///lo pines de configuración de las columnas del teclado matricial (keypad) se configuran como entradas con interrupción en flanco de bajada y con resistencia de pull-up.
  GPIO_InitStruct.Pin = KEYPAD_C4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(KEYPAD_C4_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : KEYPAD_C2_Pin KEYPAD_C3_Pin *////lo pines de configuración de las columnas del teclado matricial (keypad) se configuran como entradas con interrupción en flanco de bajada y con resistencia de pull-up.
  GPIO_InitStruct.Pin = KEYPAD_C2_Pin|KEYPAD_C3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : KEYPAD_R2_Pin KEYPAD_R4_Pin KEYPAD_R3_Pin */// Configura los pines de las filas del teclado matricial (keypad) como salidas push-pull sin resistencias de pull-up o pull-down y con baja velocidad.
  GPIO_InitStruct.Pin = KEYPAD_R2_Pin|KEYPAD_R4_Pin|KEYPAD_R3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);// Configura la prioridad de la interrupción EXTI para los pines 9 a 5.
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);// Habilita la interrupción EXTI para los pines 9 a 5.

  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);// Configura la prioridad de la interrupción EXTI para los pines 15 a 10.
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);// Habilita la interrupción EXTI para los pines 15 a 10.

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
int __io_putchar(int ch) {// Redefinición de la función putchar para enviar datos por UART2
    HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)// Maneja los errores del sistema.
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)// Reporta el nombre del archivo fuente y el número de línea donde ocurrió el error de aserción.
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

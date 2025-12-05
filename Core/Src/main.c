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
#include "model_ia.h"
#include "model_ia_data.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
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
// Buffer pour les activations du modèle IA (376 bytes)
static uint8_t ai_activations_buffer[AI_MODEL_IA_DATA_ACTIVATION_1_SIZE];

// Handle du réseau de neurones
static ai_handle network = AI_HANDLE_NULL;

// Variables pour le générateur aléatoire simple
static uint32_t random_seed = 1;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */
// Fonctions pour générer des valeurs météo réalistes
float generate_temperature_moyenne(void);
float generate_temperature_actuelle(void);
float generate_temperature_max(void);
float generate_quantite_pluie(void);
float generate_vitesse_vent(void);
float generate_pression(void);
float generate_humidite(void);
uint32_t simple_random(void);
void UART_Printf(const char *format, ...);
void UART_SendString(const char *str);
void float_to_string(float value, char *buffer);
int8_t float_to_int8(float value, float scale, int8_t zero_point);
float int8_to_float(int8_t value, float scale, int8_t zero_point);
// Fonctions de normalisation
float normalize_temperature(float temp, float min, float max);
float normalize_pluie(float pluie, float max);
float normalize_vent(float vent, float max);
float normalize_pression(float pression, float min, float max);
float normalize_humidite(float humidite);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  
  // Initialisation du modèle IA
  ai_error err;
  ai_network_params params;
  ai_buffer* ai_input;
  ai_buffer* ai_output;
  
  // Créer et initialiser le réseau
  err = ai_model_ia_create(&network, NULL);
  if (err.type != AI_ERROR_NONE) {
    Error_Handler();
  }
  
  // Obtenir les paramètres par défaut
  if (!ai_model_ia_data_params_get(&params)) {
    Error_Handler();
  }
  
  // Configurer les buffers d'activations
  AI_BUFFER_ARRAY_ITEM_SET_ADDRESS(&params.map_activations, 0, (ai_handle)ai_activations_buffer);
  
  // Initialiser le réseau
  if (!ai_model_ia_init(network, &params)) {
    Error_Handler();
  }
  
  // Obtenir les pointeurs vers les buffers d'entrée et de sortie
  ai_input = ai_model_ia_inputs_get(network, NULL);
  ai_output = ai_model_ia_outputs_get(network, NULL);
  
  // Initialiser le générateur aléatoire avec une valeur variable
  random_seed = HAL_GetTick();
  
  // Message de démarrage
  UART_SendString("\r\n=== Modele IA Meteo - Annecy Decembre 2025 ===\r\n");
  UART_SendString("Initialisation reussie!\r\n\r\n");
  
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    
    // Générer des valeurs météorologiques réalistes pour Annecy en décembre 2025
    float temp_moyenne = generate_temperature_moyenne();
    float temp_actuelle = generate_temperature_actuelle();
    float temp_max = generate_temperature_max();
    float pluie = generate_quantite_pluie();
    float vent = generate_vitesse_vent();
    float pression = generate_pression();
    float humidite = generate_humidite();
    
    // Afficher les valeurs d'entrée
    char temp_str[32];
    UART_SendString("--- Donnees meteo (Annecy, Decembre 2025) ---\r\n");
    
    UART_SendString("Temperature moyenne: ");
    float_to_string(temp_moyenne, temp_str);
    UART_SendString(temp_str);
    UART_SendString(" C\r\n");
    
    UART_SendString("Temperature actuelle: ");
    float_to_string(temp_actuelle, temp_str);
    UART_SendString(temp_str);
    UART_SendString(" C\r\n");
    
    UART_SendString("Temperature max: ");
    float_to_string(temp_max, temp_str);
    UART_SendString(temp_str);
    UART_SendString(" C\r\n");
    
    UART_SendString("Quantite de pluie: ");
    float_to_string(pluie, temp_str);
    UART_SendString(temp_str);
    UART_SendString(" mm\r\n");
    
    UART_SendString("Vitesse du vent: ");
    float_to_string(vent, temp_str);
    UART_SendString(temp_str);
    UART_SendString(" km/h\r\n");
    
    UART_SendString("Pression: ");
    float_to_string(pression, temp_str);
    UART_SendString(temp_str);
    UART_SendString(" hPa\r\n");
    
    UART_SendString("Humidite: ");
    float_to_string(humidite, temp_str);
    UART_SendString(temp_str);
    UART_SendString(" %\r\n");
    
    // Normaliser les valeurs avant quantification (plage -1.0 à 1.0)
    // Le modèle a probablement été entraîné avec des données normalisées
    // Le modèle a probablement été entraîné avec des données normalisées
    float temp_moy_norm = normalize_temperature(temp_moyenne, -10.0f, 20.0f);
    float temp_act_norm = normalize_temperature(temp_actuelle, -10.0f, 20.0f);
    float temp_max_norm = normalize_temperature(temp_max, -10.0f, 20.0f);
    float pluie_norm = normalize_pluie(pluie, 50.0f);  // Max 50mm
    float vent_norm = normalize_vent(vent, 50.0f);     // Max 50 km/h
    float pression_norm = normalize_pression(pression, 950.0f, 1050.0f);
    float humidite_norm = normalize_humidite(humidite);
    
    // Quantifier les valeurs normalisées en int8
    const float input_scale = 0.0035964646376669407f;
    const int8_t input_zero_point = -128;
    
    int8_t input_data[7] = {
      float_to_int8(temp_moy_norm, input_scale, input_zero_point),
      float_to_int8(temp_act_norm, input_scale, input_zero_point),
      float_to_int8(temp_max_norm, input_scale, input_zero_point),
      float_to_int8(pluie_norm, input_scale, input_zero_point),
      float_to_int8(vent_norm, input_scale, input_zero_point),
      float_to_int8(pression_norm, input_scale, input_zero_point),
      float_to_int8(humidite_norm, input_scale, input_zero_point)
    };
    
    // Copier les données d'entrée dans le buffer du modèle
    memcpy(ai_input[0].data, input_data, AI_MODEL_IA_IN_1_SIZE_BYTES);
    
    // Exécuter l'inférence
    ai_i32 batch = ai_model_ia_run(network, ai_input, ai_output);
    
    if (batch > 0) {
      // Récupérer le résultat (1 valeur int8)
      int8_t prediction_int8 = ((int8_t*)ai_output[0].data)[0];
      
      // Déquantifier le résultat (donne une valeur normalisée entre -1 et 1)
      const float output_scale = 0.0036209472455084324f;
      const int8_t output_zero_point = -128;
      float prediction_norm = int8_to_float(prediction_int8, output_scale, output_zero_point);
      
      // Dénormaliser pour obtenir la température en °C
      // Inverser la normalisation : de [-1, 1] à [min, max]
      float prediction_temp_moyenne = ((prediction_norm + 1.0f) / 2.0f) * (20.0f - (-10.0f)) + (-10.0f);
      
      // Afficher la prédiction
      UART_SendString("\r\n>>> PREDICTION IA <<<\r\n");
      UART_SendString("Temperature moyenne predite: ");
      float_to_string(prediction_temp_moyenne, temp_str);
      UART_SendString(temp_str);
      UART_SendString(" C\r\n\r\n");
    } else {
      UART_SendString("ERREUR: Echec de l'inference\r\n\r\n");
    }
    
    HAL_Delay(5000); // Attendre 5 secondes avant la prochaine prédiction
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
  RCC_OscInitStruct.PLL.PLLN = 180;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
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

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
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
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/**
  * @brief  Générateur aléatoire simple (Linear Congruential Generator)
  * @retval valeur aléatoire
  */
uint32_t simple_random(void) {
  random_seed = random_seed * 1103515245 + 12345;
  return (random_seed / 65536) % 32768;
}

/**
  * @brief  Génère une température moyenne réaliste pour Annecy en décembre
  * @retval température en °C (entre 2.0 et 5.5°C)
  */
float generate_temperature_moyenne(void) {
  // Température moyenne à Annecy en décembre : 2-5.5°C
  float base = 3.5f;
  float variation = ((float)simple_random() / 32768.0f) * 3.5f - 1.5f;
  return base + variation;
}

/**
  * @brief  Génère une température actuelle réaliste pour Annecy en décembre
  * @retval température en °C (entre -2.0 et 8.0°C)
  */
float generate_temperature_actuelle(void) {
  // Température actuelle à Annecy en décembre : -2 à 8°C
  float base = 3.0f;
  float variation = ((float)simple_random() / 32768.0f) * 10.0f - 5.0f;
  return base + variation;
}

/**
  * @brief  Génère une température maximale réaliste pour Annecy en décembre
  * @retval température en °C (entre 5.0 et 12.0°C)
  */
float generate_temperature_max(void) {
  // Température max à Annecy en décembre : 5-12°C
  float base = 8.5f;
  float variation = ((float)simple_random() / 32768.0f) * 7.0f - 3.5f;
  return base + variation;
}

/**
  * @brief  Génère une quantité de pluie réaliste pour Annecy en décembre
  * @retval quantité de pluie en mm (entre 0 et 25 mm)
  */
float generate_quantite_pluie(void) {
  // Pluie à Annecy en décembre : 0-25 mm/jour (souvent 0-10 mm)
  float pluie = ((float)simple_random() / 32768.0f) * 25.0f;
  // 60% de chance d'avoir moins de 5mm
  if (simple_random() % 100 < 60) {
    pluie = ((float)simple_random() / 32768.0f) * 5.0f;
  }
  return pluie;
}

/**
  * @brief  Génère une vitesse de vent réaliste pour Annecy en décembre
  * @retval vitesse en km/h (entre 5 et 35 km/h)
  */
float generate_vitesse_vent(void) {
  // Vent à Annecy en décembre : 5-35 km/h (souvent 10-20 km/h)
  float base = 15.0f;
  float variation = ((float)simple_random() / 32768.0f) * 20.0f - 10.0f;
  return base + variation;
}

/**
  * @brief  Génère une pression atmosphérique réaliste pour Annecy en décembre
  * @retval pression en hPa (entre 980 et 1020 hPa)
  */
float generate_pression(void) {
  // Pression à Annecy en décembre : 980-1020 hPa (moyenne ~1000 hPa)
  float base = 1000.0f;
  float variation = ((float)simple_random() / 32768.0f) * 40.0f - 20.0f;
  return base + variation;
}

/**
  * @brief  Génère une humidité réaliste pour Annecy en décembre
  * @retval humidité en % (entre 70 et 95%)
  */
float generate_humidite(void) {
  // Humidité à Annecy en décembre : 70-95% (souvent 75-90%)
  float base = 82.5f;
  float variation = ((float)simple_random() / 32768.0f) * 25.0f - 12.5f;
  return base + variation;
}

/**
  * @brief  Normalise une température dans la plage [-1, 1]
  * @param  temp: température à normaliser
  * @param  min: valeur minimale
  * @param  max: valeur maximale
  * @retval valeur normalisée entre -1 et 1
  */
float normalize_temperature(float temp, float min, float max) {
  float range = max - min;
  if (range == 0.0f) return 0.0f;
  // Normaliser entre -1 et 1
  return 2.0f * ((temp - min) / range) - 1.0f;
}

/**
  * @brief  Normalise la quantité de pluie dans la plage [0, 1] puis [-1, 1]
  * @param  pluie: quantité de pluie en mm
  * @param  max: valeur maximale
  * @retval valeur normalisée entre -1 et 1
  */
float normalize_pluie(float pluie, float max) {
  if (max == 0.0f) return 0.0f;
  float normalized = pluie / max;
  if (normalized > 1.0f) normalized = 1.0f;
  // Convertir de [0, 1] à [-1, 1]
  return 2.0f * normalized - 1.0f;
}

/**
  * @brief  Normalise la vitesse du vent dans la plage [0, 1] puis [-1, 1]
  * @param  vent: vitesse en km/h
  * @param  max: valeur maximale
  * @retval valeur normalisée entre -1 et 1
  */
float normalize_vent(float vent, float max) {
  if (max == 0.0f) return 0.0f;
  float normalized = vent / max;
  if (normalized > 1.0f) normalized = 1.0f;
  // Convertir de [0, 1] à [-1, 1]
  return 2.0f * normalized - 1.0f;
}

/**
  * @brief  Normalise la pression dans la plage [-1, 1]
  * @param  pression: pression en hPa
  * @param  min: valeur minimale
  * @param  max: valeur maximale
  * @retval valeur normalisée entre -1 et 1
  */
float normalize_pression(float pression, float min, float max) {
  float range = max - min;
  if (range == 0.0f) return 0.0f;
  // Normaliser entre -1 et 1
  return 2.0f * ((pression - min) / range) - 1.0f;
}

/**
  * @brief  Normalise l'humidité dans la plage [0, 1] puis [-1, 1]
  * @param  humidite: humidité en %
  * @retval valeur normalisée entre -1 et 1
  */
float normalize_humidite(float humidite) {
  // Humidité est entre 0 et 100%
  float normalized = humidite / 100.0f;
  if (normalized > 1.0f) normalized = 1.0f;
  if (normalized < 0.0f) normalized = 0.0f;
  // Convertir de [0, 1] à [-1, 1]
  return 2.0f * normalized - 1.0f;
}

/**
  * @brief  Fonction pour convertir une valeur float en int8 quantifié
  * @param  value: valeur float à quantifier (devrait être normalisée entre -1 et 1)
  * @param  scale: échelle de quantification (0.003596465 pour l'entrée)
  * @param  zero_point: point zéro (-128 pour l'entrée)
  * @retval valeur int8 quantifiée
  */
int8_t float_to_int8(float value, float scale, int8_t zero_point) {
  int32_t quantized = (int32_t)(value / scale + zero_point);
  // Saturer dans la plage int8
  if (quantized > 127) quantized = 127;
  if (quantized < -128) quantized = -128;
  return (int8_t)quantized;
}

/**
  * @brief  Fonction pour convertir une valeur int8 quantifiée en float
  * @param  value: valeur int8 quantifiée
  * @param  scale: échelle de quantification (0.003620947 pour la sortie)
  * @param  zero_point: point zéro (-128 pour la sortie)
  * @retval valeur float déquantifiée
  */
float int8_to_float(int8_t value, float scale, int8_t zero_point) {
  return (float)(value - zero_point) * scale;
}

/**
  * @brief  Envoie une chaîne de caractères via UART
  * @param  str: chaîne à envoyer
  */
void UART_SendString(const char *str) {
  uint16_t len = 0;
  while (str[len] != '\0') len++;
  if (len > 0) {
    HAL_UART_Transmit(&huart2, (uint8_t*)str, len, HAL_MAX_DELAY);
  }
}

/**
  * @brief  Convertit un float en chaîne de caractères avec 1 décimale
  * @param  value: valeur float à convertir
  * @param  buffer: buffer de sortie (doit faire au moins 16 caractères)
  */
void float_to_string(float value, char *buffer) {
  int32_t integer_part = (int32_t)value;
  float remainder = value - (float)integer_part;
  int32_t decimal_part = (int32_t)(remainder * 10.0f);
  if (decimal_part < 0) decimal_part = -decimal_part;
  
  int pos = 0;
  
  // Gérer les nombres négatifs
  if (value < 0.0f) {
    buffer[pos++] = '-';
    if (integer_part < 0) integer_part = -integer_part;
  }
  
  // Convertir la partie entière
  if (integer_part == 0) {
    buffer[pos++] = '0';
  } else {
    char temp[16];
    int temp_pos = 0;
    int32_t num = integer_part;
    while (num > 0) {
      temp[temp_pos++] = '0' + (num % 10);
      num /= 10;
    }
    // Inverser
    for (int i = temp_pos - 1; i >= 0; i--) {
      buffer[pos++] = temp[i];
    }
  }
  
  // Ajouter le point décimal
  buffer[pos++] = '.';
  
  // Ajouter la partie décimale (1 chiffre)
  buffer[pos++] = '0' + (decimal_part % 10);
  
  buffer[pos] = '\0';
}

/**
  * @brief  Fonction simplifiée pour printf via UART (sans support float)
  * @param  format: chaîne de format (sans %f)
  */
void UART_Printf(const char *format, ...) {
  char buffer[256];
  char float_buffer[16];
  va_list args;
  va_start(args, format);
  
  int i = 0, j = 0;
  while (format[i] != '\0' && j < sizeof(buffer) - 1) {
    if (format[i] == '%' && format[i+1] == '.') {
      // Format float %.1f
      if (format[i+2] == '1' && format[i+3] == 'f') {
        float value = va_arg(args, double);
        float_to_string(value, float_buffer);
        int k = 0;
        while (float_buffer[k] != '\0' && j < sizeof(buffer) - 1) {
          buffer[j++] = float_buffer[k++];
        }
        i += 4; // Skip "%.1f"
      } else {
        buffer[j++] = format[i++];
      }
    } else if (format[i] == '%' && format[i+1] == 's') {
      // Format string %s
      char *str = va_arg(args, char*);
      int k = 0;
      while (str[k] != '\0' && j < sizeof(buffer) - 1) {
        buffer[j++] = str[k++];
      }
      i += 2;
    } else if (format[i] == '%' && format[i+1] == 'd') {
      // Format int %d
      int value = va_arg(args, int);
      int len = sprintf(buffer + j, "%d", value);
      j += len;
      i += 2;
    } else if (format[i] == '%' && format[i+1] == '%') {
      // Double %%
      buffer[j++] = '%';
      i += 2;
    } else {
      buffer[j++] = format[i++];
    }
  }
  buffer[j] = '\0';
  va_end(args);
  
  if (j > 0) {
    HAL_UART_Transmit(&huart2, (uint8_t*)buffer, j, HAL_MAX_DELAY);
  }
}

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

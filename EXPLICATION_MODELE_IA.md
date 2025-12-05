# Explication du Modèle IA Météo

## 📊 Vue d'ensemble

Ce projet contient un **réseau de neurones quantifié en int8** pour la prédiction météorologique, optimisé pour fonctionner sur un microcontrôleur STM32F4.

## 🏗️ Architecture du Modèle

### Structure du réseau
```
Entrée (7 valeurs) → Couche 1 (32 neurones) → Couche 2 (16 neurones) → Sortie (1 valeur)
```

### Détails techniques

- **Type** : Réseau de neurones dense (fully connected)
- **Quantification** : int8 (entiers 8 bits) pour optimiser la mémoire
- **Entrée** : 7 valeurs int8 (probablement : température, humidité, pression, etc.)
- **Sortie** : 1 valeur int8 (prédiction météorologique)
- **Poids** : 948 bytes (stockés en Flash/ROM)
- **Activations** : 376 bytes (en RAM)
- **Opérations** : 801 MACCs (Multiplications-Accumulations)

### Couches du réseau

1. **Couche 1 (gemm_4)** : 7 → 32 neurones
   - Poids : 224 bytes (7×32)
   - Biais : 32 valeurs int32

2. **Couche 2 (gemm_5)** : 32 → 16 neurones
   - Poids : 512 bytes (32×16)
   - Biais : 16 valeurs int32

3. **Couche 3 (gemm_6)** : 16 → 1 neurone
   - Poids : 16 bytes (16×1)
   - Biais : 1 valeur int32

## 🔧 Comment utiliser le modèle

### 1. Initialisation

Le modèle doit être initialisé une fois au démarrage :

```c
ai_handle network = AI_HANDLE_NULL;
ai_error err;
ai_network_params params;
uint8_t ai_activations_buffer[AI_MODEL_IA_DATA_ACTIVATION_1_SIZE];

// Créer le réseau
err = ai_model_ia_create(&network, NULL);
if (err.type != AI_ERROR_NONE) {
    Error_Handler();
}

// Obtenir les paramètres
if (!ai_model_ia_data_params_get(&params)) {
    Error_Handler();
}

// Configurer le buffer d'activations
params.map_activations.addresses[0] = (ai_handle)ai_activations_buffer;

// Initialiser le réseau
if (!ai_model_ia_init(network, &params)) {
    Error_Handler();
}
```

### 2. Préparation des données d'entrée

Les données d'entrée doivent être quantifiées en int8. Les paramètres de quantification sont :
- **Échelle d'entrée** : 0.003596465
- **Point zéro** : -128

Exemple de conversion :
```c
int8_t float_to_int8(float value, float scale, int8_t zero_point) {
    return (int8_t)(value / scale + zero_point);
}

// Exemple : convertir une température de 25.0°C
float temperature = 25.0f;
int8_t temp_quantified = float_to_int8(temperature, 0.003596465f, -128);
```

### 3. Exécution de l'inférence

```c
ai_buffer* ai_input = ai_model_ia_inputs_get(network, NULL);
ai_buffer* ai_output = ai_model_ia_outputs_get(network, NULL);

// Préparer les 7 valeurs d'entrée
int8_t input_data[7] = {temp1, temp2, temp3, temp4, temp5, temp6, temp7};
memcpy(ai_input[0].data, input_data, AI_MODEL_IA_IN_1_SIZE_BYTES);

// Exécuter l'inférence
ai_i32 batch = ai_model_ia_run(network, ai_input, ai_output);

if (batch > 0) {
    // Récupérer le résultat
    int8_t prediction = ((int8_t*)ai_output[0].data)[0];
}
```

### 4. Déquantification du résultat

La sortie doit être déquantifiée pour obtenir une valeur float :
- **Échelle de sortie** : 0.003620947
- **Point zéro** : -128

```c
float int8_to_float(int8_t value, float scale, int8_t zero_point) {
    return (float)(value - zero_point) * scale;
}

// Déquantifier le résultat
float prediction_float = int8_to_float(prediction, 0.003620947f, -128);
```

## 📝 Exemple complet

```c
// 1. Initialisation (une seule fois)
ai_handle network;
uint8_t ai_activations_buffer[376];
// ... code d'initialisation ...

// 2. Dans la boucle principale
while (1) {
    // Préparer les données d'entrée (exemple)
    float inputs_float[7] = {20.5, 65.0, 1013.25, 10.0, 5.0, 2.0, 1.0};
    int8_t inputs_int8[7];
    
    for (int i = 0; i < 7; i++) {
        inputs_int8[i] = float_to_int8(inputs_float[i], 0.003596465f, -128);
    }
    
    // Copier dans le buffer du modèle
    memcpy(ai_input[0].data, inputs_int8, 7);
    
    // Exécuter l'inférence
    ai_i32 batch = ai_model_ia_run(network, ai_input, ai_output);
    
    if (batch > 0) {
        // Récupérer et déquantifier le résultat
        int8_t result_int8 = ((int8_t*)ai_output[0].data)[0];
        float result_float = int8_to_float(result_int8, 0.003620947f, -128);
        
        // Utiliser la prédiction (ex: envoyer via UART)
        // printf("Prédiction: %f\r\n", result_float);
    }
    
    HAL_Delay(1000);
}
```

## ⚠️ Points importants

1. **Quantification** : Les valeurs doivent être quantifiées avant d'être passées au modèle
2. **Déquantification** : Le résultat doit être déquantifié pour obtenir une valeur utilisable
3. **Mémoire** : Le buffer d'activations (376 bytes) doit être alloué statiquement
4. **Performance** : Le modèle effectue 801 opérations, ce qui est très rapide sur STM32F4

## 📊 Paramètres de quantification

### Entrée
- Format : int8
- Échelle : 0.0035964646376669407
- Point zéro : -128
- Taille : 7 bytes

### Sortie
- Format : int8
- Échelle : 0.0036209472455084324
- Point zéro : -128
- Taille : 1 byte

## 🔍 Fichiers clés

- `model_ia.h` / `model_ia.c` : API du modèle
- `model_ia_data.h` / `model_ia_data.c` : Données du modèle (poids)
- `model_ia_data_params.h` / `model_ia_data_params.c` : Paramètres de configuration
- `model_ia_generate_report.txt` : Rapport détaillé de génération

## 📚 Documentation X-CUBE-AI

Pour plus d'informations sur X-CUBE-AI, consultez la documentation STMicroelectronics.


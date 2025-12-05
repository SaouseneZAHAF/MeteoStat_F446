# Projet Météo IA - Annecy

## 📋 Description
Projet STM32F4 avec modèle d'intelligence artificielle pour la prédiction de la température moyenne à Annecy en décembre 2025.

Le modèle utilise un réseau de neurones quantifié en int8 optimisé pour fonctionner sur microcontrôleur STM32F446RETx.

## 🎯 Objectif
Prédire la température moyenne à partir de 7 paramètres météorologiques :
- Température moyenne
- Température actuelle  
- Température maximale
- Quantité de pluie
- Vitesse du vent
- Pression atmosphérique
- Humidité

## 🔧 Matériel
- **Microcontrôleur** : STM32F446RETx
- **Framework IA** : X-CUBE-AI (STMicroelectronics)
- **Modèle** : Réseau de neurones quantifié en int8
- **Communication** : UART2 (115200 bauds)

## 🏗️ Architecture du modèle

### Structure du réseau
```
Entrée (7 valeurs) → Couche 1 (32 neurones) → Couche 2 (16 neurones) → Sortie (1 valeur)
```

### Caractéristiques techniques
- **Type** : Réseau de neurones dense (fully connected)
- **Quantification** : int8 (entiers 8 bits)
- **Poids** : 948 bytes (en Flash/ROM)
- **Activations** : 376 bytes (en RAM)
- **Opérations** : 801 MACCs (Multiplications-Accumulations)

## 📊 Données d'entrée

Les valeurs sont générées de manière réaliste pour Annecy en décembre :
- **Température moyenne** : 2.0 à 5.5°C
- **Température actuelle** : -2.0 à 8.0°C
- **Température max** : 5.0 à 12.0°C
- **Quantité de pluie** : 0 à 25 mm
- **Vitesse du vent** : 5 à 35 km/h
- **Pression** : 980 à 1020 hPa
- **Humidité** : 70 à 95%

## 🚀 Utilisation

### Prérequis
- STM32CubeIDE
- STM32F446RETx Discovery Board (ou compatible)
- Terminal série (PuTTY, Tera Term, ou similaire)

### Installation
1. Cloner le dépôt :
```bash
git clone https://github.com/VOTRE_USERNAME/meteo-ia-annecy.git
```

2. Ouvrir le projet dans STM32CubeIDE :
   - File → Import → Existing Projects into Workspace
   - Sélectionner le dossier `meteo_ia`

3. Compiler le projet :
   - Project → Build All (ou Ctrl+B)

4. Flasher sur la carte :
   - Run → Debug (ou F11)

### Configuration UART
- **Port** : USART2
- **Vitesse** : 115200 bauds
- **Bits de données** : 8
- **Parité** : Aucune
- **Bits d'arrêt** : 1

### Résultat attendu
Le terminal série affiche toutes les 5 secondes :
```
--- Donnees meteo (Annecy, Decembre 2025) ---
Temperature moyenne: 3.2 C
Temperature actuelle: 1.5 C
Temperature max: 9.8 C
Quantite de pluie: 2.3 mm
Vitesse du vent: 18.5 km/h
Pression: 1005.2 hPa
Humidite: 82.3 %

>>> PREDICTION IA <<<
Temperature moyenne predite: 3.4 C
```

## 📁 Structure du projet

```
meteo_ia/
├── Core/
│   ├── Inc/          # Headers
│   └── Src/          # Code source (main.c)
├── X-CUBE-AI/
│   └── App/          # Modèle IA généré
├── Drivers/           # Drivers STM32 HAL
├── Middlewares/       # Middleware X-CUBE-AI
├── README.md          # Ce fichier
└── GUIDE_GITHUB.md   # Guide pour GitHub
```

## 🔬 Fonctionnalités

- ✅ Génération de données météo réalistes
- ✅ Normalisation des données d'entrée
- ✅ Quantification int8 pour optimisation mémoire
- ✅ Inférence IA en temps réel
- ✅ Affichage des résultats via UART
- ✅ Dénormalisation des prédictions

## 📝 Notes techniques

### Normalisation
Les données sont normalisées entre -1 et 1 avant d'être quantifiées, car le modèle a été entraîné avec des données normalisées.

### Quantification
- **Échelle d'entrée** : 0.003596465
- **Point zéro** : -128
- **Échelle de sortie** : 0.003620947
- **Point zéro** : -128

## 👤 Auteur
Votre nom

## 📅 Date
Décembre 2025

## 📄 Licence
[Spécifiez votre licence]

## 🔗 Liens utiles
- [Documentation STM32](https://www.st.com/en/microcontrollers-microprocessors/stm32f4-series.html)
- [X-CUBE-AI](https://www.st.com/en/embedded-software/x-cube-ai.html)


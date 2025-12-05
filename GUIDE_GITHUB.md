# Guide : Mettre votre code sur GitHub

## 📋 Prérequis
- Avoir un compte GitHub (créer un compte sur [github.com](https://github.com) si nécessaire)
- Avoir Git installé sur votre ordinateur

## 🚀 Étapes pour mettre votre code sur GitHub

### Étape 1 : Initialiser Git dans votre projet

Ouvrez un terminal dans le dossier `meteo_ia` et exécutez :

```bash
cd meteo_ia
git init
```

### Étape 2 : Créer un fichier .gitignore

Créez un fichier `.gitignore` à la racine du projet pour exclure les fichiers inutiles :

```
# Fichiers de build
Debug/
Release/
*.o
*.d
*.su
*.cyclo
*.elf
*.list
*.map

# Fichiers IDE
.vscode/
.idea/
*.swp
*.swo
*~

# Fichiers système
.DS_Store
Thumbs.db

# Fichiers temporaires
*.tmp
*.bak
```

### Étape 3 : Ajouter vos fichiers

```bash
git add .
git commit -m "Initial commit: Projet météo IA avec modèle de prédiction de température"
```

### Étape 4 : Créer un dépôt sur GitHub

1. Allez sur [github.com](https://github.com)
2. Cliquez sur le bouton **"+"** en haut à droite → **"New repository"**
3. Remplissez les informations :
   - **Repository name** : `meteo-ia-annecy` (ou un nom de votre choix)
   - **Description** : "Projet STM32 avec modèle IA pour prédiction météorologique à Annecy"
   - **Visibilité** : Public ou Private (selon votre choix)
   - **NE PAS** cocher "Initialize with README" (vous avez déjà des fichiers)
4. Cliquez sur **"Create repository"**

### Étape 5 : Lier votre dépôt local à GitHub

GitHub vous donnera des commandes. Exécutez-les dans votre terminal :

```bash
git remote add origin https://github.com/VOTRE_USERNAME/meteo-ia-annecy.git
git branch -M main
git push -u origin main
```

Remplacez `VOTRE_USERNAME` par votre nom d'utilisateur GitHub.

**Note** : Si c'est la première fois que vous utilisez Git, vous devrez peut-être configurer votre identité :

```bash
git config --global user.name "Votre Nom"
git config --global user.email "votre.email@example.com"
```

### Étape 6 : Obtenir le lien pour votre rapport

Une fois votre code poussé sur GitHub, vous obtiendrez un lien comme :

```
https://github.com/VOTRE_USERNAME/meteo-ia-annecy
```

Ce lien peut être ajouté directement dans votre rapport.

## 📝 Créer un README.md professionnel

Créez un fichier `README.md` à la racine du projet avec :

```markdown
# Projet Météo IA - Annecy

## Description
Projet STM32F4 avec modèle d'intelligence artificielle pour la prédiction de la température moyenne à Annecy en décembre 2025.

## Matériel
- STM32F446RETx
- X-CUBE-AI (STMicroelectronics)
- Modèle IA quantifié en int8

## Architecture du modèle
- **Entrée** : 7 paramètres météorologiques
  - Température moyenne
  - Température actuelle
  - Température maximale
  - Quantité de pluie
  - Vitesse du vent
  - Pression atmosphérique
  - Humidité
- **Sortie** : Température moyenne prédite

## Utilisation
1. Ouvrir le projet dans STM32CubeIDE
2. Compiler et flasher sur la carte STM32
3. Connecter un terminal série (115200 bauds)
4. Les prédictions s'affichent toutes les 5 secondes

## Auteur
Votre nom

## Date
Décembre 2025
```

Puis ajoutez-le :

```bash
git add README.md
git commit -m "Ajout du README"
git push
```

## 🔄 Mettre à jour le code

Quand vous modifiez votre code :

```bash
git add .
git commit -m "Description de vos modifications"
git push
```

## 📌 Badge pour votre rapport

Vous pouvez aussi ajouter un badge dans votre rapport :

```markdown
[![GitHub](https://img.shields.io/badge/GitHub-Code-blue)](https://github.com/VOTRE_USERNAME/meteo-ia-annecy)
```

## 🔐 Authentification GitHub

Si vous avez des problèmes d'authentification, utilisez un Personal Access Token :
1. GitHub → Settings → Developer settings → Personal access tokens → Generate new token
2. Utilisez ce token comme mot de passe lors du push


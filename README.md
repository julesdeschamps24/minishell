# 🐚 Minishell

> *As beautiful as a shell* — Un interpréteur de commandes minimaliste inspiré de Bash

<p align="center">
  <img src="https://img.shields.io/badge/Language-C-blue?style=for-the-badge&logo=c" alt="C"/>
  <img src="https://img.shields.io/badge/École-42-black?style=for-the-badge" alt="42"/>
  <img src="https://img.shields.io/badge/Norme-OK-success?style=for-the-badge" alt="Norminette"/>
</p>

---

## 📖 Description

**Minishell** est un projet de l'école 42 qui consiste à créer un shell Unix simplifié. Ce projet permet de comprendre en profondeur le fonctionnement des processus, des descripteurs de fichiers, des signaux et de l'interprétation de commandes.

Notre implémentation reproduit fidèlement les comportements de **Bash** pour un ensemble de fonctionnalités essentielles.

---

## ✨ Fonctionnalités

### 🎯 Fonctionnalités de base
- ✅ Affichage d'un **prompt** interactif
- ✅ **Historique** des commandes fonctionnel
- ✅ Exécution de commandes via le **PATH** ou chemin absolu/relatif

### 🔧 Commandes Built-in
| Commande | Description |
|----------|-------------|
| `echo` | Affiche du texte (supporte l'option `-n`) |
| `cd` | Change le répertoire courant |
| `pwd` | Affiche le répertoire de travail actuel |
| `export` | Définit des variables d'environnement |
| `unset` | Supprime des variables d'environnement |
| `env` | Affiche les variables d'environnement |
| `exit` | Quitte le shell avec un code de sortie |

### 📝 Gestion des quotes
- `'simple quotes'` — Empêche l'interprétation de tous les métacaractères
- `"double quotes"` — Empêche l'interprétation sauf pour `$`

### 🔀 Redirections
| Symbole | Description |
|---------|-------------|
| `<` | Redirection de l'entrée standard |
| `>` | Redirection de la sortie standard |
| `<<` | Here-document (lecture jusqu'au délimiteur) |
| `>>` | Redirection en mode append |

### 🔗 Opérateurs
| Opérateur | Description |
|-----------|-------------|
| `\|` | Pipe — Connecte la sortie d'une commande à l'entrée de la suivante |
| `&&` | ET logique — Exécute la commande suivante si la précédente réussit |
| `\|\|` | OU logique — Exécute la commande suivante si la précédente échoue |
| `()` | Sous-shell — Exécute les commandes dans un environnement enfant |

### 💲 Expansion de variables
- `$VARIABLE` — Expansion des variables d'environnement
- `$?` — Code de sortie de la dernière commande exécutée
- `*` — Wildcard pour le pattern matching (bonus)

### 🚦 Gestion des signaux
| Signal | Comportement |
|--------|--------------|
| `Ctrl+C` | Affiche un nouveau prompt sur une nouvelle ligne |
| `Ctrl+D` | Quitte le shell |
| `Ctrl+\` | Ne fait rien |

---

## 🏗️ Architecture du projet

```
minishell/
├── 📁 incs/                    # Fichiers headers
│   ├── minishell.h             # Header principal
│   ├── tokenization.h          # Structures de tokenisation
│   ├── expand.h                # Expansion de variables
│   ├── built_in.h              # Commandes intégrées
│   ├── error.h                 # Gestion des erreurs
│   └── free.h                  # Libération mémoire
├── 📁 src/
│   ├── main.c                  # Point d'entrée
│   ├── 📁 parsing/             # Analyse syntaxique et lexicale
│   ├── 📁 binary_tree/         # Arbre binaire d'exécution
│   ├── 📁 expand/              # Expansion $ et wildcards
│   ├── 📁 exec/                # Exécution des commandes
│   ├── 📁 built_in/            # Implémentation des built-ins
│   ├── 📁 signal/              # Gestion des signaux
│   └── 📁 free/                # Nettoyage mémoire
├── 📁 libft/                   # Bibliothèque C personnalisée
├── Makefile                    # Système de compilation
└── valgrind.supp               # Suppressions Valgrind
```

### 🔄 Pipeline d'exécution

```
┌─────────────┐    ┌──────────────┐    ┌─────────────┐    ┌───────────┐
│   Prompt    │ -> │ Tokenisation │ -> │   Parsing   │ -> │  Arbre    │
│   Input     │    │   Lexer      │    │   Syntax    │    │  Binaire  │
└─────────────┘    └──────────────┘    └─────────────┘    └───────────┘
                                                                │
                                                                ▼
┌─────────────┐    ┌──────────────┐    ┌─────────────┐    ┌───────────┐
│   Output    │ <- │   Exécution  │ <- │  Expansion  │ <- │   Tree    │
│   Result    │    │   Commands   │    │   $, *, ""  │    │   Setup   │
└─────────────┘    └──────────────┘    └─────────────┘    └───────────┘
```

---

## 🚀 Installation

### Prérequis
- **GCC** ou tout compilateur C compatible
- **GNU Make**
- **Readline** library

```bash
# Installation de readline sur Debian/Ubuntu
sudo apt-get install libreadline-dev

# Installation sur macOS
brew install readline
```

### Compilation

```bash
# Cloner le repository
git clone <repository-url> minishell
cd minishell

# Compiler le projet
make

# Lancer le shell
./minishell
```

### Commandes Make disponibles

| Commande | Description |
|----------|-------------|
| `make` | Compile le projet |
| `make clean` | Supprime les fichiers objets |
| `make fclean` | Supprime tout (objets + exécutable) |
| `make re` | Recompile entièrement |
| `make run` | Compile et lance le shell |
| `make run2` | Lance avec Valgrind (leak check) |
| `make run3` | Lance avec Valgrind (complet + fds) |

---

## 💡 Exemples d'utilisation

```bash
# Navigation et commandes de base
minishell$ pwd
/home/user/minishell
minishell$ cd ..
minishell$ ls -la

# Pipes et redirections
minishell$ cat file.txt | grep "pattern" | wc -l
minishell$ echo "Hello World" > output.txt
minishell$ cat << EOF
> Contenu du heredoc
> EOF

# Opérateurs logiques
minishell$ mkdir test && cd test && touch file.txt
minishell$ false || echo "La commande précédente a échoué"

# Variables d'environnement
minishell$ export MY_VAR="Hello"
minishell$ echo $MY_VAR
Hello
minishell$ echo "Exit code: $?"

# Sous-shell
minishell$ (cd /tmp && pwd) && pwd
```

---
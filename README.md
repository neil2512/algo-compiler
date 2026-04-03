# ALGO Compiler pour SIPRO

Ce projet est un compilateur transformant un pseudo-code algorithmique (syntaxe
tirée d'une extension LaTeX) en assembleur pour le processeur virtuel SIPRO
(architecture 16 bits, Big-Endian).

## Fonctionnalités

### Gestion des Appels et Récursivité

Le compilateur supporte intégralement :

- **Appels classiques** : Passage de paramètres et récupération de la valeur de
  retour via le registre AX.
- **Récursivité** : Supportée grâce à une gestion rigoureuse de la pile. Chaque
  appel génère un nouveau cadre de pile, permettant à une fonction de s'appeler
  elle-même sans écraser ses paramètres.

### Commandes supportées

Le langage utilise des balises de type LaTeX pour structurer l'algorithme :

Définit le début d'un algorithme et ses paramètres.
`\begin{algo}{nom}{params}`

Assignation d'une valeur à une variable (globale ou paramètre).
`\SET{var}{expr}`

Structure conditionnelle complète.
`\IF{cond} ... \ELSE ... \FI`

Boucle tant que la condition est vraie.
`\DOWHILE{cond} ... \OD`

Boucle itérative de start à end.
`\DOFORI{i}{start}{end} ... \OD`

Interrompt l'algo et retourne la valeur de l'expression.
`\RETURN{expr}`

Appelle un algorithme avec une liste d'arguments.
`\CALL{nom}{args}`

### Opérations et Expressions

Toutes les expressions sont évaluées en respectant les priorités mathématiques
standards :

- **Arithmétique** : +, -, \*, /
- **Logique** : && (AND), || (OR), ! (NOT)
- **Comparaison** : ==, !=, <, >, <=, >=

---

## 🛠 Utilisation

### Compilation du projet

L'outil s'appuie sur Flex et Bison pour l'analyse lexicale et syntaxique. Ils 
sont donc nécessaire à la construction de l'exécutable final.

```bash
make
```

### Exécution du compilateur

Le compilateur lit le code source depuis l'entrée standard et génère le code
assembleur vers out.asm, construit dans le répértoire courant.

```bash
./bin/compil < mon_algorithme.tex
```

### Workflow SIPRO

1. Génération : `./bin/compil < file.tex`
2. Assemblage : Utiliser l'assembleur SIPRO pour produire un a.out.
3. Exécution : Utiliser l'émulateur SIPRO pour lancer le programme binaire.

---

## 🏗 Architecture Technique

- **Gestion de la pile** : La pile SIPRO progresse vers les adresses hautes. Le
  registre BP sert de référence pour accéder aux paramètres via
  des offsets négatifs.
- **Variables Globales** : Toute variable utilisée mais non déclarée dans les
  paramètres est automatiquement détectée et allouée dans une zone de données
  statiques à la fin du fichier (.asm).
- **Alignement** : Toutes les données sont alignées sur des mots de 2 octets (16
  bits).
- **Sortie** : Le code généré est commenté section par section pour faciliter le
  débogage.

# Projet Mini-RISC – Émulateur en C

## 1. Objectif du projet

Le but de ce projet était de réaliser un émulateur Mini-RISC en C, capable d'exécuter des programmes destinés à une architecture RISC-V 32 bits. Nous voulions gérer la mémoire, les registres et les principales instructions du processeur, puis exécuter des programmes écrits en assembleur et en C.

## 2. Réalisation et choix techniques

Le projet repose principalement sur les fichiers suivants :

- `platform.c` : gestion de la mémoire et de ses accès.
- `minirisc.c` : gestion du processeur, décodage et exécution des instructions.
- `main.c` : chargement du programme et lancement de l'émulation.

La mémoire de 32 Mio est représentée par un tableau de mots de 32 bits et commence à l'adresse `0x80000000`. Les fonctions de lecture et d'écriture permettent d'accéder à des données de 8, 16 ou 32 bits. Nous utilisons des masques et des décalages de bits pour accéder à la partie souhaitée d'un mot, en vérifiant les limites de la mémoire et l'alignement des adresses.

L'exécution d'une instruction se déroule en trois étapes : récupération de l'instruction à l'adresse du PC, décodage de ses différents champs, puis exécution de l'opération et mise à jour des registres, de la mémoire ou du PC.

## 3. Tests et bilan

Les fichiers `test_operations_base.S` et `test_operations_avancees.S` ont permis de vérifier les fonctionnalités suivantes :

- Les instructions arithmétiques, logiques et les décalages.
- La lecture et l'écriture en mémoire, les branchements et les sauts.
- La multiplication, la division et le calcul du reste, y compris certains cas particuliers comme la division par zéro.

Les deux tests assembleur ainsi que le programme fourni dans `c_test_1` ont été exécutés avec succès (code de sortie égal à 0). Le programme C affiche notamment la valeur `PI: 3.14159`. Ces résultats valident les cas testés, sans garantir le fonctionnement de tous les programmes possibles.

La multiplication et la division fonctionnent avec les opérateurs du C. Nous avions envisagé de les implémenter uniquement à l'aide de boucles, mais cette méthode n'a pas été finalisée.

## 4. Compilation et exécution

Les commandes suivantes sont à exécuter depuis la racine du dépôt sous Linux (WSL dans notre cas). GCC, Make et la chaîne de compilation `riscv32-MINIRISC-elf` doivent être installés.

**Compiler l'émulateur :**

```bash
make -C minirisc
```

**Compiler et exécuter les deux tests assembleur :**

```bash
mkdir -p tests/assembleur/build
for test in base avancees; do
    riscv32-MINIRISC-elf-gcc -march=rv32im -mabi=ilp32 -nostartfiles \
        -Wl,-Ttext=0x80000000 -Wl,-e,_start \
        tests/assembleur/test_operations_${test}.S \
        -o tests/assembleur/build/${test}.elf
    riscv32-MINIRISC-elf-objcopy -O binary \
        tests/assembleur/build/${test}.elf tests/assembleur/build/${test}.bin
    ./minirisc/build/minirisc tests/assembleur/build/${test}.bin
    echo $?
done
```

**Compiler et exécuter le programme C :**

```bash
make -C c_test_1
./minirisc/build/minirisc c_test_1/build/esw.bin
echo $?
```

## 5. Difficultés et utilisation de l'IA

J'ai utilisé l'IA pour comprendre comment décomposer un mot de 32 bits en plusieurs parties et les récupérer dans des variables séparées pour les traiter. J'ai également demandé des explications sur les masques binaires et les décalages de bits pour extraire uniquement la partie qui m'intéresse. Cela m'a aidé à comprendre les accès mémoire et le décodage des instructions.

J'ai aussi utilisé l'IA pour générer les fichiers de tests assembleur supplémentaires afin de vérifier les instructions implémentées et certains cas particuliers. Son utilisation ne s'est donc pas limitée aux explications, mais a aussi concerné la génération du code de test.

## 6. Conclusion

Ce projet nous a permis de mieux comprendre le fonctionnement d'un processeur, l'organisation de la mémoire et le lien entre le langage assembleur et les instructions binaires. Une amélioration possible serait de terminer les opérations de multiplication et de division par des boucles et d'ajouter davantage de tests.

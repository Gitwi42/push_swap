# Checklist push_swap

Dernière vérification le 29 novembre 2026. Le tri complexe est appelé sous le nom `radix()` et utilise les opérations `ps_pb()`, `ps_ra()` et `ps_pa()`. La compilation échoue encore dans `adaptive.c` car le prototype `int radix(t_push_swap *stack);` manque dans `push_swap.h`.

Avec ce seul prototype ajouté dans une copie temporaire, le projet compile et les 960 exécutions de tri ont repassé le simulateur. Celui-ci a rejoué les instructions et vérifié que A était triée et B vide. Les 15 cas de parsing ont été validés lors du contrôle précédent. Le checker officiel reste à passer.

## 1. Fondations du projet
- [x] Créer le Makefile
- [x] Intégrer la libft
- [x] Créer les structures des piles A et B
- [x] Allouer les deux piles
- [x] Implémenter les 11 opérations
- [x] Tester individuellement les 11 opérations
- [x] Vérifier les opérations combinées ss, rr et rrr

Les 21 tests d’opérations ont réussi lors d’une vérification antérieure. Le fichier `tester.c` est absent du dossier actuel, donc cette série n’a pas été relancée.

## 2. Parsing et gestion des arguments

`count_options()` valide la position et la combinaison des options, puis `skip_flags()` applique ces options à la configuration. `fillstack()` lit les nombres à partir de l’indice renvoyé.

- [x] Vérifier que les arguments sont des entiers
- [x] Gérer les signes + et -
- [x] Gérer les overflows et underflows
- [x] Détecter les doublons
- [x] Afficher Error sur stderr
- [x] Gérer l'absence d'arguments sans affichage
- [x] Reconnaître les quatre sélecteurs dans les fonctions de configuration
- [x] Déclarer `count_options()` dans le header et retirer `static` de `satoi()`
- [x] Déclarer `satoi()` dans le header
- [x] Appliquer les options lues à la configuration dans `main` via `skip_flags()`
- [x] Vérifier que les options en tête sont exclues du parsing des nombres
- [x] Vérifier que le parsing accepte `--bench` avec chaque sélecteur dans les deux ordres
- [x] Vérifier que l’exécutable rejette un argument vide et une option inconnue
- [x] Vérifier le rejet des options inconnues, répétées, incompatibles ou placées après un nombre

## 3. Fonctions utilitaires
- [x] Créer une fonction is_sorted()
- [x] Éviter les opérations si la pile est déjà triée
- [x] Libérer les deux piles après le tri et en cas d’arguments invalides
- [x] Implémenter la conversion des valeurs en rangs
- [x] Implémenter la racine carrée entière
- [x] Tester `is_sorted()` sur une pile vide, un singleton, une pile triée et une pile non triée
- [x] Tester la conversion en rangs et la racine carrée entière sur des cas de base

## 4. Algorithme Simple — O(n²)
- [x] Trouver le minimum de la pile A
- [x] Choisir entre ra et rra selon le chemin le plus court
- [x] Envoyer les minimums dans B
- [x] Remettre les éléments dans A
- [x] Lancer `simple_sort()` via `run_strategy()` après validation des arguments
- [ ] Tester le tri simple avec le checker
- [ ] Optimiser les opérations inutiles

## 5. Algorithme Medium — O(n√n)
- [x] Choisir la stratégie de tri par chunks
- [x] Déterminer la taille des chunks à partir de la racine carrée du nombre d’éléments
- [x] Implémenter la répartition des éléments dans B
- [x] Implémenter la reconstruction de A en remontant les maximums de B
- [x] Appeler `medium_sort()` depuis `run_strategy()`
- [ ] Vérifier la complexité en nombre d'opérations
- [ ] Tester avec le checker

## 6. Algorithme Complex — O(n log n)
- [x] Choisir le tri radix binaire
- [x] Écrire les passes du radix binaire sur les rangs
- [x] Appeler `radix()` depuis `run_strategy()`
- [x] Déclarer `radix()` dans `push_swap.h`
- [x] Utiliser `ps_pb()`, `ps_ra()` et `ps_pa()` dans le radix
- [ ] Vérifier la complexité en nombre d'opérations
- [ ] Tester avec le checker

## 7. Algorithme Adaptive
- [x] Implémenter compute_disorder()
- [x] Définir les trois plages de désordre avec les seuils de 20 % et 50 %
- [x] Implémenter dispatch_algo()
- [x] Calculer le désordre avant toute opération quand un tri est nécessaire
- [x] Vérifier le calcul pour 0 ou 1 élément
- [ ] Valider les trois branches du mode adaptatif sur le dépôt une fois la compilation rétablie
- [x] Initialiser la configuration en mode adaptatif
- [x] Utiliser le mode adaptatif par défaut dans le parcours de tri
- [x] Tester les limites des seuils (20 % et 50 %) en appelant `dispatch_algo()` directement
- [ ] Tester les quatre sélecteurs sur différentes tailles et différents désordres

## 8. Mode --bench
- [x] Reconnaître l'option --bench dans la configuration
- [ ] Créer une structure de statistiques
- [ ] Compter le nombre total d'opérations
- [ ] Compter individuellement les 11 types d'opérations
- [ ] Afficher le désordre initial en pourcentage avec deux décimales
- [ ] Afficher le nom de la stratégie utilisée
- [ ] Afficher sa classe de complexité
- [ ] Afficher les statistiques après le tri sur stderr
- [ ] Respecter le format des exemples du sujet
- [ ] Vérifier que le benchmark ne s'affiche pas sans --bench

## 9. Optimisation et performances
- [x] Tester dans la copie les deux permutations de 2 éléments
- [x] Tester dans la copie toutes les permutations de 3 éléments
- [x] Tester dans la copie toutes les permutations de 4 et 5 éléments
- [ ] Optimiser les petits tris si nécessaire
- [ ] Trier 100 nombres en moins de 2 000 opérations
- [ ] Trier 500 nombres en moins de 12 000 opérations
- [ ] Atteindre les seuils de bonne performance
- [ ] Essayer d'atteindre les seuils d'excellente performance
- [ ] Effectuer plusieurs centaines de tests aléatoires

Sur 20 entrées aléatoires par taille, le mode par défaut a utilisé 780 à 1 084 opérations pour 100 nombres et 6 784 à 8 232 pour 500. Le mode simple a utilisé 31 308 à 33 441 opérations sur 500 nombres. Ces mesures viennent de la copie temporaire.

## 10. Vérifications finales
- [ ] Passer la Norminette sur tout le projet
- [ ] Compiler et rejouer les tests sur le dépôt après ajout du prototype de `radix()`
- [ ] Vérifier les fuites mémoire avec Valgrind
- [ ] Vérifier les échecs de malloc
- [ ] Vérifier l'absence de segmentation fault
- [ ] Vérifier les accès hors limites des tableaux
- [x] Vérifier qu’un second `make` sans modification ne relance pas l’édition des liens
- [ ] Vérifier l'absence de variables globales
- [ ] Vérifier les fonctions externes autorisées
- [ ] Vérifier que stdout contient uniquement les opérations
- [ ] Tester tous les cas d'erreur
- [ ] Vérifier que A est triée et B vide après chaque tri

## 11. README et soutenance
- [ ] Créer README.md à la racine
- [ ] Ajouter la première ligne obligatoire avec les deux logins
- [ ] Rédiger la section Description
- [ ] Rédiger la section Instructions
- [ ] Rédiger la section Resources
- [ ] Documenter l'utilisation de l'IA
- [ ] Expliquer et justifier les quatre stratégies
- [ ] Justifier les seuils du mode adaptatif
- [ ] Expliquer les complexités temporelles et spatiales
- [ ] Documenter les contributions des deux membres
- [ ] Vérifier que les deux membres figurent dans le dépôt
- [ ] Être tous les deux capables d'expliquer l'intégralité du code
- [ ] Préparer la soutenance et les éventuelles modifications de code
- [ ] Push la version finale sur le dépôt 42

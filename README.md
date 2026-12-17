# Optimisation : travaux pratiques

Les algorithmes du cours d'optimisation de la filière Mathematics and Systems Engineering de l'École Hassania des Travaux Publics (EHTP, Casablanca), écrits à la main : aucun solveur pour les méthodes continues, le C pour les méthodes de descente, Python pour la recherche opérationnelle et Pyomo pour les programmes en nombres entiers.

*Lab work from the optimisation courses of the Mathematics and Systems Engineering programme at EHTP. Comments and output are in French.*

## Contenu

| Dossier | Méthodes | Langage |
|---|---|---|
| [01-programmation-lineaire](01-programmation-lineaire) | simplexe en tableau, simplexe en deux phases (variables d'écart, d'excès et artificielles) | Python |
| [02-graphes](02-graphes) | Dijkstra, Ford (plus court et plus long chemin), Ford-Fulkerson par chaînes améliorantes | Python, C++ |
| [03-sans-contraintes](03-sans-contraintes) | gradient à pas fixe et à pas optimal, gradient conjugué, Newton, quasi-Newton DFP avec recherche linéaire d'Armijo | C |
| [04-avec-contraintes](04-avec-contraintes) | pénalisation extérieure (contraintes d'égalité, puis d'égalité et d'inégalité) | C |
| [05-nombres-entiers](05-nombres-entiers) | sac à dos, affectation, recouvrement, voyageur de commerce (modèles Pyomo avec HiGHS), heuristiques gloutonnes | Python |
| [06-conditions-kkt](06-conditions-kkt) | rapport : démonstration des conditions de Karush, Kuhn et Tucker et des conditions du second ordre | PDF |
| [rapports](rapports) | rapports des TP 3 (Newton, DFP) et 5 (pénalisation) | PDF |

## Quelques résultats

Sorties des programmes de ce dépôt (`make` puis `./bin/<nom>`).

| Programme | Problème | Résultat |
|---|---|---|
| `newton` | min (x₁ − 2)⁴ + (x₂ − 3)⁴ depuis (0, 0) | x* ≈ (1,997 ; 2,995), ‖∇f‖ ≈ 4·10⁻⁷ ; convergence seulement linéaire, car la hessienne s'annule au minimum |
| `dfp` | même fonction | ‖∇f‖ < 10⁻⁶ en 88 itérations |
| `penalisation_2d` | min x₁² + 2x₂² sous x₁ + x₂ = 2 | x ≈ (1,3332 ; 0,6666), solution exacte (4/3 ; 2/3) |
| `penalisation_3d` | min x₁² + 2x₂² + x₃² − 2x₁ − 4x₂ − 2x₃ sous une égalité et deux inégalités | f = −4 au point (1, 1, 1) |
| `dijkstra` | graphe orienté de l'énoncé | plus court chemin A, B, E de longueur 17 |

## Lancer

```sh
make                      # compile les TP en C dans bin/
./bin/newton
python3 01-programmation-lineaire/simplexe_deux_phases.py
```

Les programmes de gradient du TP 1 et du TP 2 lisent la matrice A, le vecteur b et le point de départ au clavier. Les carnets du dossier 05 demandent `pip install pyomo highspy`.

## Auteur

Hamza Idrissi Meliani, élève ingénieur à l'EHTP · [portfolio](https://hamzaidm.github.io) · [LinkedIn](https://www.linkedin.com/in/hamza-idrissi-meliani-04936038a/)

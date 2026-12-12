# Foudre-Ecole — notes pour Claude

Parcours d'apprentissage du propriétaire (novice, technicien de maintenance) pour fabriquer lui-même des plugins Foudre Audio. Il fait les exercices le soir sur son PC Windows (C:\Dev\Foudre-Ecole, Visual Studio 2026).

## Organisation
- Une leçon = un dossier `lecons/NN-nom/` (plugin JUCE complet + `LECON.md`), ajouté au `CMakeLists.txt` racine.
- `main` = les leçons avec le code de départ. `correction-NN` = la solution de l'exercice NN (partie de `main`).
- Le propriétaire travaille sur `exercice-NN` et pousse : relire son code, expliquer, ne pas corriger à sa place sauf s'il le demande.
- JUCE 8.0.4 et Foudre-core (règles de la gamme) récupérés par FetchContent.

## Pédagogie
- Français simple, comparaisons avec l'électricité / la maintenance quand ça aide.
- Code commenté en français (sans accents dans le code, accents dans les .md).
- Toujours respecter les règles de la gamme : démarrage neutre, cran au zéro, fenêtre redimensionnable.
- Une seule notion nouvelle majeure par leçon.

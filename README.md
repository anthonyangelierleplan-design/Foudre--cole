# Foudre École ⚡

Le parcours pour apprendre à fabriquer des plugins Foudre Audio, une leçon à la fois.
Chaque leçon est un petit plugin VST3 complet, que tu compiles toi-même et que tu testes dans Ableton.

## Le programme

| # | Leçon | Ce que tu apprends |
|---|-------|--------------------|
| 0 | **Les outils** | C'est quoi le C++, Visual Studio, CMake, JUCE, Git… (lecture, pas de code) |
| 1 | **Gain** | La structure d'un plugin, un paramètre, le traitement du son, le cran au zéro |
| 2 | Saturation | Ta première vraie fonction DSP : tordre le son |
| 3 | Filtre | Comment un filtre « se souvient » des échantillons précédents |
| 4 | Interface | Potards, couleurs, mise en page à la Foudre |
| 5 | Oscillateur → mini-synthé | Recevoir le MIDI, fabriquer un son de zéro |
| 6 | Le vrai code d'Orage | Lire et modifier un plugin de la gamme |

## Première installation (une seule fois)

Dans un terminal (PowerShell) :

```
cd C:\Dev
git clone https://github.com/anthonyangelierleplan-design/Foudre--cole.git Foudre-Ecole
cd Foudre-Ecole
cmake -B build -G "Visual Studio 18 2026" -A x64
```

La dernière commande télécharge JUCE : la première fois, ça prend quelques minutes.

**Dans Ableton** : Options → Préférences → Plug-ins → active « Utiliser le dossier personnalisé VST3 » et choisis `C:\Dev\Foudre-Ecole\build\lecons`.
Ableton y trouvera toutes tes leçons compilées.

## Chaque soir : la routine

1. **Récupérer les nouveautés** (nouvelles leçons) :
   ```
   cd C:\Dev\Foudre-Ecole
   git checkout main
   git pull
   ```
2. **Ouvrir la fiche** de la leçon : `lecons\NN-nom\LECON.md` (lisible aussi sur GitHub, plus joli).
3. **Créer ta branche d'exercice** (ton brouillon à toi) :
   ```
   git checkout -b exercice-01
   ```
4. **Modifier le code** dans Visual Studio (Fichier → Ouvrir → Fichier…).
5. **Compiler** (⚠️ ferme Ableton ou retire le plugin de la piste avant, sinon le fichier est verrouillé) :
   ```
   cmake --build build --config Release --target Ecole01Gain_VST3
   ```
   S'il y a des erreurs, copie-les-moi telles quelles : on les lit ensemble.
6. **Tester** dans Ableton (Options → Préférences → Plug-ins → Relancer l'analyse).
7. **Envoyer ton travail** pour que je le relise :
   ```
   git add .
   git commit -m "Exercice 1 : ce que j'ai fait"
   git push -u origin exercice-01
   ```

## Les corrections

Elles sont dans des branches à part : `correction-01`, `correction-02`…
Pour comparer ton travail avec la correction, sur GitHub : onglet **Code → Branches**, ou directement
`https://github.com/anthonyangelierleplan-design/Foudre--cole/compare/exercice-01...correction-01`
(en vert ce que la correction a de plus, en rouge ce qu'elle n'a pas).

Le conseil : n'ouvre la correction qu'après avoir vraiment essayé. Coincer fait partie de l'apprentissage !

## Le tronc commun

Les leçons utilisent les règles de la gamme écrites dans [Foudre-core](https://github.com/anthonyangelierleplan-design/Foudre-core) (`FoudreRegles.h` : cran au zéro, démarrage neutre…), exactement comme les vrais plugins.

# Leçon 0 : les outils, à quoi sert quoi

**Objectif :** comprendre ce qui se passe entre « j'écris du texte » et « mon plugin tourne dans Ableton ».
Pas de code à écrire ce soir : juste lire, et faire l'installation du README à la fin.

---

## 1. Un programme, c'est quoi ?

Un ordinateur ne comprend qu'une seule chose : des suites de 0 et de 1, des instructions très basiques
(« additionne ces deux nombres », « range ce résultat là »). Personne n'écrit ça à la main.

Donc on écrit le programme dans un **langage** lisible par un humain, puis un outil le **traduit** en 0 et 1.

| Ce qu'on écrit | Ce que l'ordinateur exécute |
|---|---|
| le **code source** (fichiers `.cpp` et `.h`) | le **programme compilé** (ici, un fichier `.vst3`) |
| le plan de la machine | la machine construite |

> 💡 Comme en maintenance : le **schéma électrique** n'est pas l'armoire. Mais si le schéma est juste
> et bien suivi, l'armoire marche. Et pour modifier l'armoire, on reprend d'abord le schéma.

## 2. Le C++

C'est **le langage** dans lequel on écrit le code source. Il en existe des centaines (Python, Java, Kotlin
pour tes applis Android…). Pour l'audio, presque tout le monde utilise le C++, pour une raison simple : **il est très rapide**.

Un plugin doit traiter 48 000 échantillons par seconde et par canal, **sans jamais être en retard**,
sinon on entend des craquements. Le C++ donne ce contrôle fin sur la vitesse. En échange, il est plus
exigeant : la moindre faute de frappe et il refuse de compiler.

À quoi ressemble une ligne de C++ :
```cpp
float volume = 0.5f;          // je cree une "boite" nommee volume, qui contient 0,5
echantillon = echantillon * volume;   // je multiplie l'echantillon par le volume
```
- `float` : le **type** de la boîte (ici, un nombre à virgule) ;
- `;` : la fin d'une instruction, comme un point en fin de phrase. **Un oubli = une erreur** ;
- `//` : un commentaire, ignoré par l'ordinateur, écrit pour les humains ;
- `{ }` : les accolades regroupent des instructions en un bloc, comme un sous-ensemble sur un schéma.

## 3. Le compilateur

C'est **le traducteur** : il lit tes fichiers C++ et fabrique le programme en 0 et 1.
Il est très strict : à la moindre faute, il s'arrête et affiche une **erreur de compilation**, avec le fichier
et le numéro de ligne. Ce n'est pas grave, c'est même normal : ça arrive des dizaines de fois par jour, même aux pros.

Sur ton PC, le compilateur s'appelle **MSVC**. Il est fourni avec Visual Studio.

## 4. Visual Studio

C'est **l'atelier**. Il regroupe :
- un **éditeur de texte** fait pour le code (couleurs, autocomplétion, erreurs soulignées en rouge) ;
- le **compilateur** MSVC ;
- un **débogueur** pour regarder le programme tourner pas à pas (on verra ça plus tard).

Tu pourrais écrire du C++ dans le Bloc-notes. Visual Studio rend juste tout plus confortable.

## 5. CMake

Un plugin, c'est beaucoup de fichiers : les tiens, ceux de JUCE, ceux de Foudre-core. Il faut dire au compilateur
**lesquels assembler, dans quel ordre et avec quels réglages**. C'est le rôle de CMake.

Les fichiers `CMakeLists.txt` sont **la nomenclature et la gamme de montage** :
« prends ces pièces, ajoute JUCE, fabrique un VST3 qui s'appelle comme ça ».
CMake lit ça et prépare le projet pour Visual Studio. Puis Visual Studio compile.

Les deux commandes du README :
- `cmake -B build …` : **prépare** le chantier dans le dossier `build` (une seule fois) ;
- `cmake --build build …` : **compile** (à chaque modification).

## 6. JUCE

Pour fabriquer un plugin à partir de rien, il faudrait écrire soi-même : comment ouvrir une fenêtre sous Windows,
comment dessiner un potard, comment dialoguer avec Ableton au format VST3… Des mois de travail avant le premier son.

**JUCE est une boîte de pièces détachées toutes prêtes** pour l'audio : fenêtres, potards, boutons, filtres,
gestion des paramètres, format VST3… Toi, tu n'écris que ce qui fait **ton** plugin.

> 💡 Comme quand tu montes une armoire : tu n'usines pas toi-même les contacteurs et les disjoncteurs,
> tu prends du matériel standard et tu fais **ton câblage**. JUCE, c'est le matériel standard.

Dans le code, tout ce qui commence par `juce::` vient de JUCE (`juce::Slider` = un potard, par exemple).

## 7. VST3 et Ableton

**VST3 est une norme** : une façon convenue pour qu'un plugin et un logiciel de musique se parlent.
Ableton est l'**hôte** : il charge le plugin, lui envoie le son par blocs et récupère le résultat.

> 💡 C'est une **prise normalisée** : n'importe quel appareil aux normes se branche sur n'importe quelle prise.
> N'importe quel VST3 se charge dans n'importe quel logiciel compatible VST3.

## 8. Git et GitHub

**Git** est un **carnet de maintenance** pour le code : chaque modification enregistrée (un **commit**)
garde qui a changé quoi, quand et pourquoi. On peut toujours revenir en arrière.

Une **branche**, c'est une version parallèle : tu fais tes essais sur `exercice-01` sans toucher à `main`.

**GitHub** est le site qui garde une copie de ce carnet **en ligne** : tu y envoies ton travail (`push`),
tu récupères le mien (`pull`). Et à chaque envoi, GitHub **compile tout seul** sur une machine Windows
(onglet « Actions ») pour vérifier que tout marche.

## 9. Le terminal (PowerShell)

C'est une fenêtre où l'on donne des ordres à l'ordinateur **en les tapant** au lieu de cliquer.
Les commandes du README (`cd`, `git`, `cmake`) se tapent là. `cd C:\Dev`, par exemple, veut dire
« va dans le dossier C:\Dev ».

## 10. Le chemin complet

```
  Tu écris le code         CMake prépare        Visual Studio (MSVC)       Ableton
  (.cpp, .h)        ──►    le chantier    ──►   compile             ──►    charge le .vst3
       ▲                   (+ JUCE,              = fabrique le             et lui envoie
       │                    + Foudre-core)        fichier .vst3            le son
       │
  Git garde l'historique, GitHub en garde une copie et compile aussi de son côté
```

## Ce qu'il faut retenir

| Outil | Son rôle en une phrase |
|---|---|
| **C++** | la langue dans laquelle on écrit |
| **Compilateur (MSVC)** | traduit le C++ en programme |
| **Visual Studio** | l'atelier : on y écrit et on y compile |
| **CMake** | la nomenclature : dit quoi assembler |
| **JUCE** | le matériel standard de l'audio |
| **VST3** | la prise normalisée entre plugin et Ableton |
| **Git / GitHub** | le carnet de maintenance, en local et en ligne |

## À faire ce soir

1. Lire cette fiche (tu viens de le faire 👍).
2. Faire la **première installation** du `README.md` : c'est l'occasion de voir Git et CMake en action.
3. Passer à la **leçon 1**. Si un mot te bloque, demande-moi : il n'y a pas de question bête.

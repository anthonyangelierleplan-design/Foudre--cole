# Leçon 1 : le plugin Gain

> Pas encore lu la [leçon 0](../00-les-outils/LECON.md) ? Commence par elle : elle explique les outils.

**Objectif :** comprendre comment est fait un plugin, de l'intérieur, avec le plus simple qui existe : un potard de volume.

---

## 1. Un plugin, c'est deux morceaux

| Fichier | Rôle | Image |
|---|---|---|
| `PluginProcessor` | **traite le son** | le moteur |
| `PluginEditor` | **affiche la fenêtre** | le tableau de bord |

Les deux sont séparés : Ableton peut faire tourner le moteur **sans ouvrir la fenêtre** (quand tu fermes le plugin, le son continue).
Ils communiquent par les **paramètres** : le potard de la fenêtre écrit une valeur, le moteur la lit.

Chaque morceau a deux fichiers :
- le `.h` (en-tête) = **la liste** de ce que contient la classe, comme la nomenclature d'une machine ;
- le `.cpp` = **le détail** de comment chaque fonction marche.

## 2. Le son, vu par un plugin

Le son arrive en **échantillons** : des nombres entre -1 et +1, 44 100 ou 48 000 par seconde et par canal.
Chaque nombre = la position de la membrane du haut-parleur à cet instant.

Ableton ne les envoie pas un par un mais **par blocs** (512 par exemple), et appelle à chaque fois la fonction
`processBlock`. C'est **le cœur de tout plugin**. Ouvre `PluginProcessor.cpp` et trouve-la.

Changer le volume, c'est **multiplier** chaque échantillon :

| Multiplicateur | En dB | Effet |
|---|---|---|
| × 1 | 0 dB | rien ne change |
| × 2 | ≈ +6 dB | plus fort |
| × 0,5 | ≈ -6 dB | moins fort |
| × 0 | -∞ dB | silence |

Les dB, c'est la façon dont l'oreille perçoit le volume. Le potard parle en dB (plus naturel), et
`juce::Decibels::decibelsToGain` convertit en multiplicateur pour le calcul.

> 💡 Comme en électricité : un atténuateur en dB, tu connais. Ici c'est exactement pareil, mais avec des nombres.

## 3. Les trois fonctions à connaître

1. **`creeLesParametres()`** : la déclaration des potards (nom, plage, valeur de départ).
   Le départ est à **0 dB** : c'est la règle du **démarrage neutre** de la gamme.
2. **`prepareToPlay()`** : appelée avant de jouer, pour régler ce qui dépend de la fréquence d'échantillonnage.
3. **`processBlock()`** : le traitement, bloc après bloc.

## 4. Deux détails « pro » déjà présents

- **Le lissage (`SmoothedValue`)** : si le volume sautait d'un coup quand tu tournes le potard, tu entendrais
  des petits clics (« zipper noise »). Là, il glisse en 50 ms vers la nouvelle valeur.
- **Le cran au zéro (`PotardFoudre`, dans `PluginEditor.h`)** : la fonction `snapValue` corrige la valeur
  pendant que tu tournes. Près de 0 dB (2 % de la course), elle « colle » à 0. La zone de 2 % vient de
  `FoudreRegles.h` dans Foudre-core : la même règle pour toute la gamme.

## 5. À faire ce soir

1. Suis l'installation du `README.md` (une seule fois).
2. Compile la leçon **telle quelle** et charge « Ecole 01 Gain » sur une piste dans Ableton.
   Vérifie : le son passe sans changement à l'ouverture, le potard colle au zéro, la fenêtre s'agrandit par le coin.
3. **Échauffement** : change la plage du potard pour aller de **-48 dB à +6 dB**. Recompile, vérifie.
   *(Indice : c'est dans `creeLesParametres()`.)*

## 6. L'exercice : ajoute un potard « Panoramique »

Ajoute un deuxième potard **PAN** qui envoie le son à gauche ou à droite :
- plage de **-100** (tout à gauche) à **+100** (tout à droite), départ à **0** (au centre, démarrage neutre) ;
- cran au zéro au centre, comme le gain ;
- les deux potards côte à côte dans la fenêtre.

**Le principe du calcul :** au centre, gauche et droite × 1. Vers la droite, on baisse la gauche ; vers la gauche, on baisse la droite.
La version la plus simple, avec `pan` ramené entre -1 et +1 :
```
gaucheMultiplicateur = (pan > 0) ? 1 - pan : 1
droiteMultiplicateur = (pan < 0) ? 1 + pan : 1
```

**Les étapes, dans l'ordre :**
1. `PluginProcessor.cpp` → `creeLesParametres()` : déclare le paramètre `"pan"` (copie le bloc du gain et adapte-le).
2. `PluginProcessor.cpp` → `processBlock()` : lis `"pan"`, calcule les deux multiplicateurs, applique-les selon le canal
   (`canal == 0` c'est la gauche, `canal == 1` la droite).
3. `PluginEditor.h` : ajoute un `PotardFoudre potardPan;`, une `juce::Label etiquettePan;` et une attache `attachePan`.
   ⚠️ L'attache doit être déclarée **après** son potard (C++ construit les membres dans l'ordre où ils sont écrits).
4. `PluginEditor.cpp` : dans le constructeur, initialise l'attache et rends le potard visible ; dans `resized()`,
   coupe la zone en deux (`zone.removeFromLeft (zone.getWidth() / 2)`) pour placer les deux potards côte à côte.

**Bonus** si tu es en forme : un bouton **Ø** (inversion de phase) qui multiplie le signal par -1.
*(Indice : `juce::AudioParameterBool` et `juce::AudioProcessorValueTreeState::ButtonAttachment`.)*

## 7. Quand c'est fini (ou si tu coinces)

Pousse ta branche (`git push -u origin exercice-01`) et dis-le-moi : je relis ton code et je te fais un retour.
La correction est dans la branche `correction-01`.

## Petit lexique

- **Classe** : un « plan » d'objet (comme le plan d'un moteur) ; on en fabrique des exemplaires.
- **Fonction** : un bloc de code qui fait une tâche, appelé par son nom.
- **`float`** : un nombre à virgule.
- **`const`** : une valeur qui ne changera plus.
- **`for`** : une boucle, « répète pour chaque… ».
- **`//`** : un commentaire, ignoré par le compilateur, écrit pour les humains.

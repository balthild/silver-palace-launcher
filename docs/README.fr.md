# Lanceur Silver Palace pour Mac (non officiel, expérimental)

[English](../README.md) · [한국어](README.ko.md) · [日本語](README.ja.md) · [简体中文](README.zh-Hans.md) · [繁體中文](README.zh-Hant.md) · [ไทย](README.th.md) · **Français** · [Deutsch](README.de.md) · [Español](README.es.md) · [Русский](README.ru.md) · [Português (Brasil)](README.pt-BR.md) · [Bahasa Indonesia](README.id.md)

Questions et problèmes : rejoignez la [communauté Discord](https://discord.gg/y9mxJv2ctT).

Un lanceur qui fait tourner la version PC de Silver Palace sur les Mac à puce Apple, avec Wine et D3DMetal (Apple GPTK).
Projet non officiel, sans lien avec Elementa Games, Apple ou CodeWeavers. Les risques pour votre compte de jeu sont à votre charge.

## Configuration requise

| | |
|---|---|
| Puce | Puce Apple (M1 ou plus récent). Les Mac Intel ne sont pas pris en charge |
| macOS | 27 recommandé. Le jeu s’ouvre sur 26.6 ou ultérieur. Sous macOS 26.2, la fenêtre du jeu n’apparaît jamais et sa mémoire ne cesse d’augmenter ([#6](https://github.com/SELCORE/silver-palace-launcher/issues/6)) ; le même Mac lance le jeu après la mise à jour vers macOS 27. Les versions 26.3 à 26.5 n’ont pas été testées. Le lanceur lui-même s’ouvre à partir de 14 Sonoma et, sous 27, propose une fois la mise à jour avant de jouer |
| Rosetta 2 | Nécessaire. Dans le Terminal : `softwareupdate --install-rosetta --agree-to-license` |
| Espace disque | 115 Go pour le jeu (configuration PC officielle, environ 124 Go selon le calcul de macOS) et environ 1 Go pour Wine. Le lanceur vérifie l'espace libre avant de télécharger le jeu |
| Apple GPTK | Recommandé (voir [D3DMetal](#d3dmetal-apple-gptk) plus bas) |

### Configuration Mac attendue (estimations)

Ce sont des estimations, pas des limites testées. Elles suivent les rapports du tableau [Compatibilité Mac](#compatibilité-mac-rapports-reçus-jusquici) ci-dessous, qui recevra des chiffres en exploration et en combat au fil des rapports. Le jeu est un jeu PC Windows qui tourne via Wine et Rosetta 2 : un Mac doit donc avoir plus de marge que la configuration Windows officielle (minimum GTX 1060 et 12 Go de RAM, recommandé RTX 3060 et 16 Go).

| | Minimum (estimation) | Recommandé (estimation) | Testé |
|---|---|---|---|
| Puce | M1 Pro, M2 Pro, M3 ou M4 | M3 Max, M4 Pro, M5 Pro ou plus récent | M5 Pro (GPU 16 cœurs) |
| Mémoire | 16 Go (les Mac à 8 Go ne devraient pas le faire tourner correctement) | 24 Go ou plus | |
| macOS | 26.6 | 27 ou plus récent | 27 |
| Espace libre | 115 Go pour le jeu + environ 1 Go pour Wine | Idem, avec de la marge pour les patchs | |
| Silver Wine | Allégé (environ 56 Mo à télécharger, environ 1 Go de moins sur le disque ; pas plus rapide) | Standard | Les deux |
| Réglages | Qualité basse, upscaler activé, limite à 30 FPS | Qualité élevée, DLSS (MetalFX), 60 FPS | Écran titre en 3600x2338, qualité élevée : 60 FPS à 60 Hz (GPU environ 12 ms par image) ; 107-120 FPS à 120 Hz avec DLSS (MetalFX). Le jeu utilisait environ 2,2-2,8 Go de mémoire et 1,5-2,5 cœurs CPU à 60 FPS |

### Compatibilité Mac (rapports reçus jusqu'ici)

Ce que des joueurs et le développeur ont vu sur leur propre Mac. Une ligne par rapport ; un Mac absent du tableau peut tout de même fonctionner.

| Mac | Puce | Mémoire | macOS | Graphismes | Résultat | Détails | Source |
|---|---|---|---|---|---|---|---|
| MacBook Pro (Mac17,9) | M5 Pro, 16-core GPU | 24 GB | 27.0.1 | DXMT | ✅ Jouable | Parties du 14/12 mesurées avec Metal HUD (scènes non notées, images plafonnées à 60) : 50-58 FPS en moyenne ; dans les parties les plus longues, la pire seconde était à 10-36 FPS. La mémoire du processus selon Metal HUD a culminé à environ 16 Go | développeur |
| Mac17,2 | M5 | 16 GB | 27.2.1 | D3DMetal 4.0 beta 4 | ✅ Jouable | Le même Mac que la ligne 26.2, après la mise à jour de macOS. Les pages web du jeu (User Center) fermaient le jeu en DX11 jusqu'à la v0.3.32 | [#6](https://github.com/SELCORE/silver-palace-launcher/issues/6), [#12](https://github.com/SELCORE/silver-palace-launcher/issues/12) |
| Mac mini | M6 (as reported) | 16 GB | 27.2 | D3DMetal 4.0 beta 4 | ✅ Jouable | Écran 4K à l'échelle 1x : 3840x2160 avec MetalFX depuis la v0.3.21 | [#8](https://github.com/SELCORE/silver-palace-launcher/issues/8) |
| Mac16,9 | M4 Max | 64 GB | 27.2.1, 26.6.2 | DXMT, D3DMetal 3.0 | ⚠️ Jouable, avec un problème | La fenêtre du jeu s'ouvre sur les deux. La connexion n'a marché qu'après avoir remplacé Safari par Chrome comme navigateur par défaut | [#7](https://github.com/SELCORE/silver-palace-launcher/issues/7) |
| MacBook Pro | M5 Max, 32-core GPU | — | 27.2.1 | D3DMetal 3.0 | ⚠️ Jouable, avec un problème | 4K Très élevé avec DLSS Qualité : blocage du GPU dans une scène de dialogue après environ 15 minutes. Aucun souci avec MetalFX désactivé et brouillard et éclairage volumétriques sur Moyen | Reddit |
| — | M4 Pro | — | 27.2.1 | D3DMetal, DX11 | ⚠️ Jouable, avec un problème | La page de connexion du jeu restait noire en DX11. Aucun souci avec DirectX sur Auto ou DX12 | Discord |
| Mac17,3 | M5 | 16 GB | 26.6.2 | DXMT | ✅ Jouable | La personne a joué et dit que ça tournait bien | [#11](https://github.com/SELCORE/silver-palace-launcher/issues/11) |
| Mac17,2 | M5 | 16 GB | 26.2 | DXMT, D3DMetal | ❌ Pas de fenêtre de jeu | La mémoire augmente d'environ 125 Mo par seconde et la fenêtre ne s'ouvre jamais, avec les deux moteurs | [#5](https://github.com/SELCORE/silver-palace-launcher/issues/5), [#6](https://github.com/SELCORE/silver-palace-launcher/issues/6) |
| Mac16,6 | M4 Max | 36 GB | 15.5 | D3DMetal 3.0 | ❌ Pas de fenêtre de jeu | La mémoire augmente d'environ 100 Mo par seconde jusqu'à 27 Go et la fenêtre ne s'ouvre jamais | [#9](https://github.com/SELCORE/silver-palace-launcher/issues/9) |

Pas encore de rapport : macOS 26.3 à 26.5, Mac avec 8 Go, puces M1 et M2, et FPS et mémoire en exploration et en combat. **Ajoutez votre Mac :** activez **Réglages > Graphismes > Metal HUD**, jouez un moment avec le jeu au premier plan, puis choisissez **Signaler un problème > Ça marche : partager les résultats de mon Mac**. Le rapport contient votre Mac, macOS et vos réglages, ainsi que la mémoire, le CPU et les FPS de chaque minute de la dernière partie (les 5 premières minutes après l'ouverture de la fenêtre, en général l'écran titre et la connexion, sont comptées à part). Sans Metal HUD, le rapport n'a que la mémoire et le CPU.

## Installation

1. Téléchargez `SilverPalaceLauncher.dmg` depuis les [Releases](https://github.com/SELCORE/silver-palace-launcher/releases/latest).
2. Ouvrez l'image disque et faites glisser **Silver Palace Launcher** dans le dossier **Applications**.
3. Ouvrez-le depuis Applications. L'app n'est pas notarisée, donc macOS bloque la première ouverture : allez dans **Réglages Système > Confidentialité et sécurité** et cliquez une fois sur **Ouvrir quand même**.

## Premiers pas

Au premier lancement, le lanceur vous demande sa langue. Vous pouvez choisir parmi les 12 langues du jeu et la changer plus tard dans **Réglages > Lanceur**.

Le grand bouton en bas à droite indique l'étape suivante. Il suffit de le suivre dans l'ordre.

1. **Préparer** : télécharge le Wine compilé pour Silver Palace (Silver Wine) et crée l'environnement Windows.
2. **Télécharger** : télécharge l'installateur PC depuis le [site officiel](https://silverpalace.elementagames.com), le lance dans Wine pour installer le lanceur officiel, puis passe directement à l'étape 3. Suivez vous-même les étapes de l'installateur, y compris l'acceptation des conditions.
3. **Télécharger le jeu** : le lanceur officiel télécharge le jeu (environ 42 Go) en arrière-plan, avec sa fenêtre masquée. La progression s'affiche sur la carte de gauche.
4. **Jouer** : le lanceur officiel masqué démarre le jeu. Le jeu ne fonctionne que s'il est démarré par le lanceur officiel ; ce lanceur appuie donc à votre place sur le bouton de démarrage du lanceur officiel. La connexion au compte se fait dans le jeu.

Les mises à jour du jeu sont aussi faites en arrière-plan par le lanceur officiel. Pour voir son écran, appuyez sur **Afficher le lanceur**.

## D3DMetal (Apple GPTK)

Silver Palace est un jeu Unreal Engine 5 : le moteur graphique par défaut est donc D3DMetal, qui prend en charge DirectX 12. D3DMetal ne peut pas être redistribué, vous devez donc le télécharger vous-même : sur [developer.apple.com](https://developer.apple.com/download/all/?q=Evaluation%20environment%20for%20Windows%20games), téléchargez « Evaluation environment for Windows games » avec votre compte Apple puis importez-le dans **Réglages > Graphismes**. Sans lui, le jeu démarre en mode DirectX 11 avec DXMT.

## Réglages (⌘,)

- **Jeu** : jeu et lanceur officiel installés, analyse du dossier du jeu, DirectX (auto/DX11/DX12), arguments du jeu
- **Wine** : le Wine utilisé, winecfg, terminal Wine, lecteur C
- **Graphismes** : D3DMetal/DXMT, MetalFX, import de D3DMetal, Retina, HUD Metal, mode Jeu de macOS
- **Lanceur** : langue, comportement après le jeu, icône dans la barre des menus et raccourcis, temps de jeu, arrière-plan, mises à jour
- **Avancé** : saisie, dépannage, anti-triche, dossier de données, nettoyage, désinstallation

La **compatibilité tpshell** dans **Avancé > Anti-triche** est désactivée sur les nouvelles installations (depuis 0.3.27 ; les réglages existants ne changent pas). Elle fournit au shell de protection de Tencent des remplaçants pour deux fonctions de ntdll ; si l'anti-triche considère cela comme une modification, le compte peut être banni.

## Fonctions pratiques

- **Icône dans la barre des menus** : état et temps de jeu du jour, Jouer, capture d'écran, fermeture forcée, signaler un problème
- **Raccourcis** : ⌘⇧9 capture la fenêtre du jeu (enregistrée dans Images > Silver Palace), ⌃⌥⌘G force la fermeture du jeu, du lanceur officiel et de Wine
- **Pendant la partie** : la fenêtre du lanceur passe dans le Dock et revient quand le jeu se ferme (modifiable)
- **Temps de jeu** : aujourd'hui, les 7 derniers jours, au total. Enregistré uniquement sur ce Mac
- **Détection de blocage** : prévient quand la fenêtre du jeu ne répond plus depuis plus de 30 secondes et, si vous le souhaitez, ferme le jeu après une minute de plus
- **Garde-mémoire** : tant que la fenêtre du jeu n’est pas apparue, le lanceur additionne la mémoire de tous les processus Wine qu’il a lancés (le jeu, le lanceur officiel, les services de Wine), comptée comme dans le Moniteur d’activité. Si elle dépasse 70 % de la mémoire du Mac (40 % en cas de pression mémoire critique) et que le jeu n’a toujours pas de fenêtre, il met le jeu en pause, enregistre un rapport mémoire pour le rapport de problème et ferme le jeu avant que macOS ne commence à suspendre des apps. Un jeu qui a affiché sa fenêtre n’est jamais fermé pour sa consommation de mémoire
- **Journal de diagnostic et vérification graphique** : si la fenêtre du jeu n’apparaît jamais, activez Réglages > Avancé > Journal de diagnostic et appuyez une fois sur Jouer. Le lanceur note ce que faisaient Wine et le moteur graphique (erreurs, fonctions manquantes, DLL chargées, exceptions) dans un journal de taille limitée. Chaque rapport de problème lance aussi une courte vérification graphique sans le jeu (l’horloge du GPU répond-elle, ce que le moteur graphique annonce) et commence par un résumé des lignes les plus parlantes, pour qu’elles restent quand le rapport est raccourci pour le lien GitHub. Les fichiers du jeu ne sont pas touchés.
- **Signaler un problème** : crée un rapport en anglais sans vos données personnelles, à envoyer comme issue GitHub. Vous pouvez rédiger la description en français
- **Correction de la saisie** : évite que le coréen, le japonais ou le chinois tapés dans le jeu se décomposent
- **Stockage** : déplacer le dossier de données (Wine, environnement Windows, jeu) vers un SSD externe, faire le ménage ou désinstaller

## Mises à jour du lanceur

Au démarrage, le lanceur cherche une nouvelle version ; s'il y en a une, il affiche les nouveautés puis se met à jour. Il vérifie la somme de contrôle et la signature du fichier téléchargé et garde la version précédente, que vous pouvez restaurer dans **Réglages > Lanceur**.

## En cas de problème

- Si l'écran du jeu est noir ou semble figé, cliquez sur la fenêtre du jeu pour la mettre au premier plan. Quand elle est cachée par d'autres fenêtres, le jeu arrête de s'afficher.
- Si le problème persiste, envoyez un rapport avec **Réglages > Avancé > Signaler un problème…**
- Les détails techniques (ligne de commande, compilation, runtime Wine) sont dans le [README en anglais](../README.md).

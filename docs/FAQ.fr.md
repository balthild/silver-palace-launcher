# Lanceur Silver Palace pour Mac : FAQ

[English](FAQ.en.md) · [한국어](FAQ.ko.md) · [日本語](FAQ.ja.md) · [简体中文](FAQ.zh-Hans.md) · [繁體中文](FAQ.zh-Hant.md) · [ไทย](FAQ.th.md) · **Français** · [Deutsch](FAQ.de.md) · [Español](FAQ.es.md) · [Русский](FAQ.ru.md) · [Português (Brasil)](FAQ.pt-BR.md) · [Bahasa Indonesia](FAQ.id.md)

Problèmes fréquents et leurs solutions. Si rien ici ne vous aide, envoyez un rapport depuis le lanceur ou posez votre question sur [Discord](https://discord.gg/y9mxJv2ctT).

## Installation et téléchargement

### 1. macOS bloque l'app à la première ouverture

Ouvrez-le depuis Applications. L'app n'est pas notarisée, donc macOS bloque la première ouverture : allez dans **Réglages Système > Confidentialité et sécurité** et cliquez une fois sur **Ouvrir quand même**.

### 2. Le téléchargement bloque sur « Vérification de l'installateur officiel », ou dit qu'il est impossible de joindre l'adresse de l'installateur officiel

Depuis certains réseaux, le serveur officiel ne répond pas. Depuis la 0.3.34, le lanceur attend au plus 45 secondes par essai, puis télécharge l'installateur directement depuis le réseau de téléchargement officiel (CDN) : mets d'abord le lanceur à jour. Si ça échoue encore, télécharge toi-même le programme d'installation PC sur le site officiel et choisis-le avec **Réglages > Jeu > Jeu installé > Installer depuis le programme d'installation…**.

### 3. « Téléchargement bloqué » s'affiche alors que le lanceur officiel indique « Installation » (par exemple arrêté à 44,1 Go)

Le téléchargement est terminé et le lanceur officiel vérifie et décompresse les fichiers. Pendant cette étape, le dossier de téléchargement ne grossit plus, et les anciennes versions croyaient à tort qu'il était bloqué. Depuis la 0.3.33, c'est « Décompression des fichiers du jeu » qui s'affiche. N'appuie pas sur Reprendre : attends la fin. La décompression demande aussi de l'espace disque, garde donc assez d'espace libre.

### 4. En installant sur un disque externe, l'installateur affiche `Storage available: -1B`

Ça arrivait quand les données du lanceur avaient été déplacées sur un disque externe et que le dossier d'installation était un chemin `Z:\Volumes\…`. C'est corrigé dans Silver Wine sp12 (lanceur 0.3.30) : vérifie dans **Réglages > Wine** que l'environnement est sp12 ou plus récent. Garde le dossier d'installation par défaut `C:\Program Files\SilverPalaceLauncherGlobal` : il est stocké sur le disque qui contient les données du lanceur, donc il finit de toute façon sur le disque externe.

### 5. Le jeu est installé, mais le lanceur me demande de le télécharger à nouveau (environ 123 Go)

Le lanceur a perdu l'emplacement du jeu. Depuis la 0.3.29, il le recherche toutes les 30 secondes tant qu'il est ouvert. Pour chercher tout de suite, appuie sur **Réglages > Jeu > Jeu installé > Rechercher à nouveau**. S'il ne trouve toujours pas le jeu, envoie un rapport avant de retélécharger. ([#11](https://github.com/SELCORE/silver-palace-launcher/issues/11))

## Lancer le jeu

### 6. Appuyer sur Jouer ne fait rien, et Afficher le lanceur indique “no Qt platform plugin could be initialized”

Passer le moteur graphique sur D3DMetal supprimait d3d9.dll, dont la fenêtre du lanceur officiel a besoin. Corrigé dans la 0.3.29 : après la mise à jour, le fichier est remis tout seul quand tu appuies sur Jouer. Si ça arrive encore, appuie sur **Réglages > Avancé > Dépannage > Réparer le lanceur**.

### 7. La fenêtre du jeu n'apparaît jamais et la mémoire ne cesse d'augmenter

Cela arrive sur macOS 26.2 et antérieur (15 aussi). Après la mise à jour vers macOS 27, le jeu s'est ouvert.

### 8. L'écran du jeu est noir ou semble figé

Cliquez sur la fenêtre du jeu pour la mettre au premier plan. Quand elle est cachée par d'autres fenêtres, le jeu arrête de s'afficher.

### 9. Ouvrir le User Center affiche une « fatal error » et le jeu se ferme

Les pages web du jeu (User Center, fenêtre de connexion) sont affichées par un navigateur intégré qui ne peut pas utiliser le GPU sous Wine. Depuis la 0.3.32, le lanceur fait afficher ces pages sans GPU (`r.CEFGPUAcceleration=0` dans Engine.ini) avant chaque lancement. Mets le lanceur à jour. ([#12](https://github.com/SELCORE/silver-palace-launcher/issues/12))

## Connexion

### 10. La connexion finit par « Échec de l'authentification »

La connexion au jeu s'ouvre dans votre navigateur par défaut. Avec Safari par défaut elle échouait ; définir un autre navigateur comme Chrome par défaut a réglé le problème.

### 11. La fenêtre de connexion du jeu est noire

Cela arrive avec DX11. Réglez Réglages > Jeu > DirectX sur Auto ou DX12.

### 12. La connexion échoue avec l'erreur -21001, ou la page de connexion charge sans fin

Le jeu n'arrive pas à joindre ses serveurs de configuration ou de connexion. Les joueurs Windows l'ont aussi : c'est un problème de réseau, pas du lanceur ni de Wine. Vérifie que `login.elementagames.com` s'ouvre dans ton navigateur, et essaie un autre réseau (partage de connexion du téléphone) ou un VPN vers Singapour ou le Japon. Un joueur dont le Wi-Fi échouait a pu se connecter via le partage de connexion de son téléphone.

## Image et graphismes

### 13. L'image du jeu est délavée, trop claire et grise

Cela peut arriver quand la sortie HDR du jeu est activée. Depuis la 0.3.31, le lanceur désactive le HDR à chaque lancement du jeu. Quittez le jeu et relancez-le depuis le lanceur. Si l'image reste délavée, choisissez D3DMetal dans Réglages > Graphismes > Moteur.

### 14. Taches noires ou trous sur les arbres, les cheveux, les piliers et d'autres objets

C'est un problème connu du moteur DXMT. Dans **Réglages > Graphismes**, réglez Moteur graphique > Moteur sur **D3DMetal** (par défaut) puis relancez le jeu. Détails : [#10](https://github.com/SELCORE/silver-palace-launcher/issues/10)

### 15. Sur un écran 4K, le jeu s'affiche en 8K

Désactivez « Résolution Retina » dans Réglages > Graphismes. Depuis 0.3.21, elle se désactive seule quand la mise à l'échelle macOS est à 1x.

### 16. Avec MetalFX (DLSS) activé, le jeu se fige et se ferme pendant une scène de dialogue

Cela a été signalé comme un délai GPU dépassé avec des réglages lourds comme 4K Très élevé. Désactivez MetalFX dans Réglages > Graphismes, choisissez TSR ou FSR comme anticrénelage dans le jeu et baissez la qualité du brouillard et de l'éclairage volumétriques sur Moyen.

## Manettes et chat

### 17. La manette n'est pas détectée, ou les indications de boutons alternent entre manette et clavier

Vérifiez dans Réglages > Wine que le runtime est sp11 ou plus récent, puis reconnectez la manette. Si cela continue, envoyez un rapport.

### 18. J'utilise une DualSense mais je vois des boutons Xbox (Y A X)

Choisissez PlayStation dans Réglages > Avancé > Manette > Icônes des boutons. Le changement s'applique quand le jeu est fermé.

### 19. Dans le chat, le coréen n'apparaît qu'après avoir appuyé sur Espace

Correction en cours. Appuyez une fois sur Espace avant Entrée pour que la dernière lettre soit aussi envoyée.

## Performances

### 20. Moins de 16 Go de mémoire, et le jeu saccade ou se ferme

Le jeu recommande 16 Go ou plus. Fermez les autres apps pendant le jeu et essayez Configuration modeste dans Réglages > Wine.

## Toujours pas réglé ?

- Envoyez un rapport avec **Réglages > Avancé > Signaler un problème…**. Vous pouvez écrire en français.
- Posez votre question dans la [communauté Discord](https://discord.gg/y9mxJv2ctT).
- Problèmes connus et autres rapports : [GitHub Issues](https://github.com/SELCORE/silver-palace-launcher/issues)

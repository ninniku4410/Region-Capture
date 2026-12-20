# Region Capture · v1.0.1

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture est un plugin gratuit pour OBS Studio sous Windows. Faites glisser la souris pour sélectionner une zone : le plugin détecte automatiquement la fenêtre cible et suit ses déplacements. Il ne passe jamais automatiquement à une capture du bureau si la fenêtre disparaît.

**Testé par le développeur sous Windows 10 64 bits avec OBS Studio 32.0.4. Les autres versions ne sont pas vérifiées. **

## Fonctionnalités

Détection automatique, suivi de la fenêtre et effacement de la sélection. Les captures et images d’attente trop grandes sont réduites proportionnellement au canevas de base d’OBS, sans agrandir les petites.

## Installation (Windows 64 bits)

Fermez complètement OBS. Téléchargez `Region_Capture_Manual_v1.0.1.zip` depuis Releases, décompressez puis copiez le dossier `obs-region-capture` dans `C:\ProgramData\obs-studio\plugins\`. Vérifiez `bin\64bit\obs-region-capture.dll` et les 15 fichiers `.ini` dans `data\locale`, puis redémarrez OBS. Vous pouvez également utiliser `Region_Capture_Setup_v1.0.1.exe` si disponible.

Pour mettre à jour une compilation locale, remplacez la DLL et les 15 fichiers de langue de `obs-region-capture\data\locale\` par ceux du même paquet de sources. Copier uniquement la DLL laisse les nouveaux contrôles sans traduction. Le script fourni `Install-Windows.ps1` installe les deux.

**Configuration requise :** OBS Studio 32 ou ultérieur (64 bits). Les versions plus anciennes d’OBS ne peuvent pas charger le plugin.

**SmartScreen :** L’installeur et la DLL ne sont pas signés numériquement ; Windows SmartScreen peut donc afficher un avertissement. Téléchargez-les uniquement depuis les GitHub Releases officielles et comparez les valeurs SHA256 de `SHA256SUMS.txt`.

**Désinstallation :** Version installeur : fermez OBS puis désinstallez « Region Capture (OBS Plugin) » dans Paramètres > Applications de Windows. Version ZIP manuelle : fermez OBS puis supprimez le dossier `C:\ProgramData\obs-studio\plugins\obs-region-capture`. Seul le dossier de Region Capture est supprimé ; OBS, les autres plugins et les collections de scènes ne sont pas modifiés.

## Utilisation

Ajoutez Region Capture aux Sources d’OBS et ouvrez les Propriétés. Cliquez sur **Sélectionner une zone en faisant glisser**, puis faites glisser sur la fenêtre cible. Terminez la sélection avec la coche verte ✓ ou Entrée ; annulez avec le bouton d’annulation, ×, un clic droit ou Échap.

**Appliquer immédiatement la zone de capture** détermine le moment de l’application.

- **Désactivé (par défaut) :** ✓ revient aux Propriétés. Vérifiez la nouvelle zone dans l’aperçu supérieur, puis cliquez sur **OK** dans cette fenêtre pour l’appliquer. Annuler, Échap ou fermer les Propriétés abandonne la proposition non appliquée.
- **Activé :** ✓ applique immédiatement la zone et ferme les Propriétés via l’action OK habituelle d’OBS.

L’option est mémorisée par source. Les propriétés de Region Capture ont un fond gris anthracite, un en-tête et un cadre d’aperçu ; les autres sources gardent le thème OBS. Avant validation, la proposition apparaît uniquement dans les Propriétés, jamais dans la sortie de cette source. Il n’y a plus de fenêtre de confirmation distincte.

Pendant la vérification, les coordonnées apparaissent au-dessus de l’aperçu ; les champs numériques sont masqués et le bouton des valeurs par défaut est désactivé. Un nouveau glissement remplace la proposition. Le mode de capture, le curseur et l’image d’attente restent modifiables comme auparavant et l’aperçu les reflète. **Annuler** abandonne la proposition et restaure les réglages présents à l’ouverture des Propriétés. **Effacer la sélection de capture** abandonne la proposition et réinitialise la cible et les coordonnées, en conservant l’image d’attente. Hors vérification, les champs numériques agissent directement.

## Image d’attente

Sélectionnez un fichier PNG/JPEG local. L’image apparaît avant la sélection, après son effacement, lorsque la fenêtre d’origine est réduite ou fermée, ou quand son titre ou sa classe change (par exemple après avoir détaché un onglet du navigateur). Les interruptions temporaires donnent une sortie transparente. Ajustez la taille et la position dans OBS : elles sont mémorisées séparément de la capture. Retirer l’image ne supprime pas le fichier.

## Limitations

La capture d’une région du bureau n’est pas prise en charge. D’autres sources « Capture d’écran » dans OBS peuvent afficher le bureau. Le titre de la fenêtre, sa réduction ou certains jeux peuvent arrêter la capture. La zone recadrée n’est pas redimensionnée proportionnellement à la fenêtre. Faites un enregistrement local avant de diffuser.

- **Après un redémarrage :** si seul OBS redémarre et que la fenêtre cible reste ouverte, la capture reprend. Après le redémarrage de l’application cible ou de Windows, elle n’est pas restaurée automatiquement (image d’attente ou transparence) ; sélectionnez de nouveau la zone. Aucune autre fenêtre n’est jamais affichée à sa place.
- **Fenêtres portant le même titre :** OBS recherche les fenêtres par titre, classe et exécutable, et non par un identifiant unique. Si une autre fenêtre portant exactement le même titre est ouverte, la sélection est refusée ou la sortie reste transparente jusqu’à ce qu’il n’en reste qu’une. Tant que la sortie est masquée, un avertissement avec des instructions s’affiche en haut des propriétés de la source.
- Les fenêtres masquées, par exemple sur d’autres bureaux virtuels, ne peuvent pas être sélectionnées.
- **Méthode de capture :** Automatique privilégie WGC lorsqu’il est disponible dans OBS ; sinon, la sélection automatique d’OBS reste active (généralement BitBlt). Un écran noir n’est pas détecté de manière fiable. En cas de problème, choisissez manuellement BitBlt ou WGC. Une bordure jaune peut apparaître avec WGC selon la version de Windows. Les sources de capture de fenêtre/jeu déjà existantes gardent leurs propres paramètres.
- **L’audio n’est pas capturé.** Ajoutez séparément une source audio OBS (par exemple Capture audio d’application).
- **Capturer le curseur** modifie aussi le réglage du curseur d’une source de capture de jeu/fenêtre existante réutilisée par Region Capture ; la modification subsiste après la suppression de Region Capture.
- La sélection d’une zone est impossible si le rectangle englobant tous les écrans dépasse 40 millions de pixels.

## Licence

Logiciel gratuit et libre, fourni avec le code source correspondant et la licence GNU GPL version 2. Ce n’est pas un produit officiel ni approuvé par OBS Project. Les relectures linguistiques sont bienvenues.

Copyright (C) 2026 ninniku4410. Distribué sous la GNU GPL version 2 ou (à votre choix) toute version ultérieure, sans aucune garantie. Tous les paquets contiennent le code source correspondant complet, y compris les scripts de compilation et d’empaquetage et le script de l’installeur (`installer.iss`). Les seuls composants tiers sont libobs d’OBS Studio (GPL-2.0-or-later), Qt 6 fourni avec OBS et le runtime Microsoft Visual C++ ; l’installeur est créé avec Inno Setup.


## Soutenir le développement

Toutes les fonctionnalités de Region Capture restent gratuites, avec ou sans don. Pour soutenir le développement, consultez les [contributions volontaires](../SUPPORT.md). Les dons ne débloquent aucune fonction et ne donnent pas droit à une assistance prioritaire.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)

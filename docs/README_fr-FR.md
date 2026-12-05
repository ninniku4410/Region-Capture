# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture est un plugin gratuit pour OBS Studio sous Windows. Faites glisser la souris pour sélectionner une zone : le plugin détecte automatiquement la fenêtre cible et suit ses déplacements. Il ne passe jamais automatiquement à une capture du bureau si la fenêtre disparaît.

**Testé par le développeur sous Windows 10 64 bits avec OBS Studio 32.0.4. Les autres versions ne sont pas vérifiées. **

## Fonctionnalités

Détection automatique, suivi de la fenêtre et effacement de la sélection. Les captures et images d’attente trop grandes sont réduites proportionnellement au canevas de base d’OBS, sans agrandir les petites.

## Installation (Windows 64 bits)

Fermez complètement OBS. Téléchargez `Region_Capture_Manual_v1.0.0.zip` depuis Releases, décompressez puis copiez le dossier `obs-region-capture` dans `C:\ProgramData\obs-studio\plugins\`. Vérifiez `bin\64bit\obs-region-capture.dll` et les 15 fichiers `.ini` dans `data\locale`, puis redémarrez OBS. Vous pouvez également utiliser `Region_Capture_Setup_v1.0.0.exe` si disponible.

## Utilisation

Ajoutez Region Capture aux Sources d’OBS, ouvrez les propriétés et cliquez sur « Sélectionner une zone en faisant glisser ». Tracez la zone et validez avec la coche verte. Annulez avec Échap, un clic droit ou le bouton d’annulation. « Effacer la sélection de capture » réinitialise la fenêtre et les coordonnées de découpe.

## Image d’attente

Sélectionnez un fichier PNG/JPEG local. L’image apparaît avant la sélection, après son effacement ou à la fermeture de la fenêtre cible. La réduction de la fenêtre et les interruptions temporaires donnent une sortie transparente. Ajustez la taille et la position dans OBS : elles sont mémorisées séparément de la capture. Retirer l’image ne supprime pas le fichier.

## Limitations

La capture d’une région du bureau n’est pas prise en charge. D’autres sources « Capture d’écran » dans OBS peuvent afficher le bureau. Le titre de la fenêtre, sa réduction ou certains jeux peuvent arrêter la capture. La zone recadrée n’est pas redimensionnée proportionnellement à la fenêtre. Faites un enregistrement local avant de diffuser.

## Licence

Logiciel gratuit et libre, fourni avec le code source correspondant et la licence GNU GPL version 2. Ce n’est pas un produit officiel ni approuvé par OBS Project ou XSplit. Les relectures linguistiques sont bienvenues.


## Soutenir le développement

Toutes les fonctionnalités de Region Capture restent gratuites, avec ou sans don. Pour soutenir le développement, consultez les [contributions volontaires](../SUPPORT.md). Les dons ne débloquent aucune fonction et ne donnent pas droit à une assistance prioritaire.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)

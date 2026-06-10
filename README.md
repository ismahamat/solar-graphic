# Projet OpenGL M1

Scene de systeme solaire en C++/OpenGL. Le projet charge des modeles OBJ avec TinyOBJLoader, utilise des materiaux MTL, des textures, un shader Blinn-Phong, une ambiance hemispherique, une skybox cubemap simple et un rendu hors ecran via FBO avant affichage avec correction gamma.

## Compilation

Prerequis sur macOS avec Homebrew :

```sh
brew install glew glm
make
```

Sur macOS, le Makefile utilise le GLUT natif du systeme. Ca evite de passer par XQuartz pour lancer la fenetre.

Lancement :

```sh
make run
```

## Controles

- `W`, `A`, `S`, `D` : deplacement horizontal.
- `Q`, `E` : descendre / monter.
- Souris bouton gauche : regarder autour de soi.
- `O` : activer/desactiver la camera en orbite autour du soleil.
- `ESC` : quitter.

## Fonctionnalites realisees

- Chargement OBJ/MTL avec TinyOBJLoader.
- Objets charges : Soleil, Mercure, Venus, Terre, Lune, Mars, Jupiter, Saturne, anneau de Saturne, Uranus et Neptune.
- VBO et EBO pour les meshes, avec attributs de sommets configures au dessin pour rester compatible OpenGL 2.1.
- Materiaux ambiant, diffus, speculaire et shininess.
- Textures chargees avec stb_image pour plusieurs objets, et materiaux simples pour d'autres.
- Illumination Blinn-Phong avec lumiere au centre de la scene.
- Mode Lambert simple sur certains objets.
- Environment map speculaire simple sur la Lune et Uranus.
- Ambiance hemispherique pour simuler une lumiere indirecte diffuse.
- Effet Fresnel avec teinte atmospherique par planete, inspire des principes Rayleigh/Mie.
- Soleil emissif avec variation procedurale animee dans le shader.
- FBO simple avec depth buffer, puis post-traitement exposition, vignette et gamma.
- Uniforms classiques pour envoyer `view`, `projection` et position camera aux shaders.
- Skybox cubemap procedurale en 512x512 par face, avec fond spatial, petites etoiles et nebulosites legeres.

## Correspondance avec le sujet

- Partie 1.a : les planetes sont des fichiers `.obj` triangules avec `v`, `vt`, `vn` et faces `v/vt/vn`.
- Partie 1.b : les couleurs et shininess viennent du fichier `assets/models/solar.mtl`.
- Partie 1.c : l'ambiante hemispherique simule une partie diffuse indirecte, et la cubemap sert aussi a une speculaire indirecte simple.
- Partie 1.d : la scene est rendue dans un FBO avant d'etre recopiee dans le backbuffer.
- Partie 2 : chaque objet a sa translation, rotation, echelle et vitesse propre.
- Partie 3 : skybox, post-traitement et Fresnel simple sont presents.

## Limites

Le systeme solaire est stylise. Les planetes reutilisent une geometrie de sphere simple pour garder le code lisible et proche des TD. Sur macOS, le GLUT natif donne un contexte OpenGL 2.1, donc les UBO ont ete remplaces par des uniforms classiques. Il n'y a pas d'ImGui, pas de compute shader et pas de moteur 3D.

## Credits

- Textures planetes, Lune, Soleil, anneau de Saturne et fond Voie lactee : Solar System Scope, `https://www.solarsystemscope.com/textures/`.
- Licence indiquee par Solar System Scope : Creative Commons Attribution 4.0 International, `https://creativecommons.org/licenses/by/4.0/`.
- Inspiration shader atmosphere/Fresnel : Sean O'Neil, "Accurate Atmospheric Scattering", GPU Gems 2, Chapter 16, NVIDIA Developer, `https://developer.nvidia.com/gpugems/gpugems2/part-ii-shading-lighting-and-shadows/chapter-16-accurate-atmospheric-scattering`.
- Implementation shader du projet : adaptation locale GLSL 120, pas de code source externe copie tel quel.

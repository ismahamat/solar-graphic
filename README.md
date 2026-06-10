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
- VAO, VBO et EBO pour les meshes.
- Materiaux ambiant, diffus, speculaire et shininess.
- Textures chargees avec stb_image.
- Illumination Blinn-Phong avec lumiere au centre de la scene.
- Ambiance hemispherique pour simuler une lumiere indirecte diffuse.
- Effet Fresnel simple sur les contours.
- FBO simple avec depth buffer, puis post-traitement exposition, vignette et gamma.
- Uniforms classiques pour envoyer `view`, `projection` et position camera aux shaders.
- Skybox cubemap.

## Limites

Le systeme solaire est stylise. Les planetes reutilisent une geometrie de sphere simple pour garder le code lisible et proche des TD. Sur macOS, le GLUT natif donne un contexte OpenGL 2.1, donc les UBO ont ete remplaces par des uniforms classiques. Il n'y a pas d'ImGui, pas de compute shader et pas de moteur 3D.

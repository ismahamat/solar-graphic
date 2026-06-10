# Memoire OpenGL TD pour le projet C++

Cette archive sert de reference pour le futur projet de Computer Graphics. Elle resume les notions presentes dans les TD fournis et fixe un cadre strict pour rester proche de ce qui a ete vu en cours.

Objectif pratique : quand du code sera genere plus tard, il devra pouvoir etre justifie par cette memoire. Si une bibliotheque, une technique ou une abstraction n'apparait pas ici, il faut la considerer comme hors cadre sauf validation explicite.

## Sources analysees

Les supports viennent du dossier `/Users/ismahamat/Downloads/TP Computer G`.

| PDF | Role dans la progression |
| --- | --- |
| `Introduction à OpenGL - TD(1).pdf` | Bases OpenGL classique : primitives, attributs, fenetrage, transformations fixes, projections, camera, face culling. |
| `TD OpenGL moderne 4A partie 01.pdf` | Passage au pipeline programmable : shaders, attributs, VBO, IBO/EBO, VAO, draw calls. |
| `Quelques précisions sur le pipeline OpenGL.pdf` | Vue conceptuelle du pipeline GPU : sommets, shaders, rasterization, fragments, memoires GPU. |
| `OpenGL - passage 2D vers 3D.pdf` | Coordonnees homogenes, uniforms, transformations 2D, projection orthographique, rasterization, back face culling. |
| `OpenGL - TP Transformations.pdf` | Matrices 2D/3D, `mat2`, `mat4`, scale, rotation, translation, projection orthographique et perspective. |
| `Complement TP OpenGL - Transformations et Projections.pdf` | Rappel pipeline, espaces de coordonnees, model/view/projection, viewport, cameras et projections. |
| `OpenGL - TP OpenGL moderne 02 - rendu 3D simple.pdf` | Cube 3D en perspective, rotation, depth test, culling, normales, objet 3D simple. |
| `OpenGL - TP illumination - partie 01.pdf` | Equation de Phong, lumieres, materiaux, Blinn-Phong, attenuation et lumieres omnidirectionnelles. |
| `OpenGL - TP  Textures-2.pdf` | Bitmap, texture object, sampler, UV, formats, `glTexImage2D`, parametrage de texture. |
| `OpenGL - TP OpenGL moderne - 05 - gamma et ambient simple-2.pdf` | Correction gamma, sRGB, lecture/ecriture couleur, ambient hemispherique. |
| `OpenGL TP - Cube mapping - env map - partie 01.pdf` | Cube map, skybox, environment mapping, textures `GL_TEXTURE_CUBE_MAP`. |
| `OpenGL moderne  - Phong revu et Introduction au PBR.pdf` | Limites de Phong, Blinn-Phong modifie, roughness, Fresnel, conservation d'energie, introduction PBR. |
| `OpenGL moderne -  Rendu de scène avancé et instancing.pdf` | Draw calls, groupement de mesh, buffers avances, instancing, `glDrawElementsInstanced`. |

## Progression pedagogique a retenir

### 1. OpenGL classique

Les premiers TD partent d'OpenGL comme machine a etats. On manipule des primitives simples et des attributs fixes.

Notions vues :
- primitives par sommets ;
- attributs de couleur avec `glColor***` ;
- sommets avec fonctions de type `glVertex***` ;
- orientation des primitives et ordre des sommets ;
- activation du face culling avec `GL_CULL_FACE` ;
- fenetrage et viewport ;
- matrices fixes avec `glMatrixMode`, `glLoadIdentity`, `glRotatef`, `glScalef`, `glTranslatef`.

Ce qu'il faut comprendre :
- l'ordre des sommets determine la face avant/arriere ;
- OpenGL conserve les etats tant qu'ils ne sont pas modifies ;
- les transformations classiques servent de base, mais le projet doit plutot tendre vers le pipeline moderne avec shaders.

Sources principales :
- `Introduction à OpenGL - TD(1).pdf`
- `OpenGL - passage 2D vers 3D.pdf`

### 2. Passage vers OpenGL moderne

Les TD font ensuite passer la logique du pipeline fixe vers le pipeline programmable.

Notions vues :
- creation, compilation et linkage de shaders ;
- vertex shader pour transformer les sommets ;
- fragment shader pour calculer la couleur finale ;
- attributs de sommets ;
- uniforms pour transmettre des donnees globales au shader ;
- classe type `GLShader` pour encapsuler chargement, compilation et linkage.

Ce qu'il faut comprendre :
- les attributs varient par sommet : position, couleur, normale, UV ;
- les uniforms sont constants pendant un draw call : matrices, couleur de lumiere, position camera, parametres de materiau ;
- le vertex shader est l'endroit naturel pour appliquer les matrices model/view/projection ;
- le fragment shader est l'endroit naturel pour textures, illumination et correction gamma.

Sources principales :
- `TD OpenGL moderne 4A partie 01.pdf`
- `Quelques précisions sur le pipeline OpenGL.pdf`
- `OpenGL - passage 2D vers 3D.pdf`
- `Complement TP OpenGL - Transformations et Projections.pdf`

### 3. VBO, IBO/EBO, VAO et draw calls

Les TD modernes presentent le stockage GPU et l'organisation des attributs.

Notions vues :
- VBO pour stocker les donnees de sommets ;
- IBO/EBO pour stocker les indices ;
- VAO pour memoriser la configuration des attributs ;
- `glBindBuffer`, `glBufferData`, `glVertexAttribPointer` ;
- `glDrawArrays` pour dessiner des sommets sequentiels ;
- `glDrawElements` pour dessiner avec indices ;
- cout des draw calls et interet de grouper les rendus.

Ce qu'il faut comprendre :
- les donnees geometriques doivent etre envoyees au GPU une fois, puis reutilisees ;
- les indices evitent de dupliquer inutilement les sommets ;
- le VAO reduit le code repetitif de configuration ;
- un projet propre doit separer donnees de mesh, configuration OpenGL et rendu.

Sources principales :
- `TD OpenGL moderne 4A partie 01.pdf`
- `Quelques précisions sur le pipeline OpenGL.pdf`
- `OpenGL moderne -  Rendu de scène avancé et instancing.pdf`

### 4. Transformations, matrices et coordonnees homogenes

La partie mathematique revient dans plusieurs TD. Elle est centrale pour la modelisation 3D.

Notions vues :
- matrices 2D avec `mat2` ;
- matrices homogenes 3D avec `mat4` ;
- translation, rotation, scale ;
- multiplication matricielle ;
- ordre des transformations ;
- coordonnees homogenes ;
- distinction entre transformations lineaires et affines ;
- passage d'un espace objet vers monde, camera, clip space, puis viewport.

Ce qu'il faut comprendre :
- une translation ne rentre pas dans une matrice 3x3 lineaire simple, d'ou l'usage des coordonnees homogenes ;
- les transformations se composent par multiplication de matrices ;
- l'ordre compte : `translation * rotation * scale` ne produit pas le meme resultat que `rotation * translation * scale` ;
- les matrices doivent etre envoyees aux shaders via uniforms ;
- GLM est acceptable car il est mentionne dans les TD, mais il faut comprendre ce qu'il fait.

Sources principales :
- `OpenGL - TP Transformations.pdf`
- `OpenGL - passage 2D vers 3D.pdf`
- `Complement TP OpenGL - Transformations et Projections.pdf`
- `Introduction à OpenGL - TD(1).pdf`

### 5. Projections, camera et viewport

Les TD insistent sur la difference entre scene 3D, repere GPU et canevas 2D.

Notions vues :
- projection orthographique ;
- projection perspective ;
- viewport ;
- camera/vue ;
- matrices model, view et projection ;
- affichage 2D en pixels comme cas particulier ;
- passage des coordonnees normalisees vers la fenetre.

Ce qu'il faut comprendre :
- la projection orthographique conserve les tailles relatives, pratique pour UI/2D ou vues techniques ;
- la projection perspective simule la profondeur, indispensable pour une scene 3D credible ;
- la camera peut etre vue comme une transformation inverse du monde ;
- le viewport convertit le resultat projete vers les pixels de la fenetre.

Sources principales :
- `Complement TP OpenGL - Transformations et Projections.pdf`
- `OpenGL - TP Transformations.pdf`
- `OpenGL - passage 2D vers 3D.pdf`
- `OpenGL - TP OpenGL moderne 02 - rendu 3D simple.pdf`

### 6. Rendu 3D simple

Le rendu 3D attendu commence par des formes simples construites a la main.

Notions vues :
- cube 3D en perspective ;
- rotation d'objet ;
- activation du depth test avec `GL_DEPTH_TEST` ;
- face culling ;
- normales de faces ;
- normales par sommet pour adoucir les aretes ;
- objet plus complexe type Stanford Dragon comme exercice de rendu 3D.

Ce qu'il faut comprendre :
- sans depth test, les triangles peuvent s'afficher dans un ordre incoherent ;
- le culling evite de dessiner les faces arriere, mais exige une orientation correcte des triangles ;
- les normales sont indispensables pour l'illumination ;
- pour un projet strict TD, il vaut mieux modeliser des objets simples a la main plutot que charger des modeles complexes via une bibliotheque externe.

Sources principales :
- `OpenGL - TP OpenGL moderne 02 - rendu 3D simple.pdf`
- `Introduction à OpenGL - TD(1).pdf`
- `OpenGL - passage 2D vers 3D.pdf`

### 7. Textures

Les TD introduisent le texturing avec une distinction claire entre image source et texture GPU.

Notions vues :
- bitmap : largeur, hauteur, composantes RGB/RGBA, type de donnees ;
- texture object ;
- sampler dans le shader ;
- coordonnees UV ;
- formats internes et formats de donnees ;
- `glTexImage2D` ;
- `glTexParameteri` ;
- chargement d'image possible avec `stb`.

Ce qu'il faut comprendre :
- une image chargee en memoire CPU n'est pas encore une texture OpenGL ;
- il faut creer un texture object, envoyer les pixels au GPU, puis lier le sampler au fragment shader ;
- les UV relient chaque sommet a une zone de l'image ;
- le filtrage et le wrapping sont des etats de texture importants.

Sources principales :
- `OpenGL - TP  Textures-2.pdf`
- `OpenGL TP - Cube mapping - env map - partie 01.pdf`
- `OpenGL - TP OpenGL moderne - 05 - gamma et ambient simple-2.pdf`

### 8. Illumination Phong et Blinn-Phong

L'illumination des TD reste dans un cadre classique et comprehensible.

Notions vues :
- composantes emissive, ambient, diffuse et specular ;
- normales ;
- direction de lumiere ;
- position camera/vue ;
- shininess ;
- materiaux ;
- modele de Phong complet ;
- modele Blinn-Phong avec half-vector ;
- attenuation ;
- lumieres omnidirectionnelles.

Ce qu'il faut comprendre :
- l'ambient donne une base de lumiere globale ;
- le diffuse depend de l'angle entre normale et direction de lumiere ;
- le specular depend de la direction de vue et du reflet ou half-vector ;
- le shininess controle la concentration du reflet ;
- les materiaux doivent etre envoyes au shader sous forme de coefficients/couleurs.

Sources principales :
- `OpenGL - TP illumination - partie 01.pdf`
- `OpenGL moderne  - Phong revu et Introduction au PBR.pdf`

### 9. Gamma, sRGB et ambient hemispherique

Les TD ajoutent une correction importante sur la perception des couleurs.

Notions vues :
- difference entre valeurs lineaires et valeurs perceptuelles ;
- correction gamma en lecture et en ecriture ;
- usage possible des formats/fonctions OpenGL lies au sRGB ;
- ambient simple ;
- illumination ambiante hemispherique.

Ce qu'il faut comprendre :
- les calculs d'illumination doivent idealement se faire en espace lineaire ;
- afficher directement une couleur calculee peut donner un rendu trop sombre ou incorrect ;
- l'ambient hemispherique permet de varier la lumiere ambiante selon l'orientation de la normale.

Sources principales :
- `OpenGL - TP OpenGL moderne - 05 - gamma et ambient simple-2.pdf`
- `OpenGL moderne  - Phong revu et Introduction au PBR.pdf`

### 10. Cubemap et environment mapping

La cubemap est vue comme technique avancee mais compatible avec les TD.

Notions vues :
- cube map composee de six textures ;
- cible `GL_TEXTURE_CUBE_MAP` ;
- skybox ;
- environment mapping ;
- reflexions simples basees sur direction de vue et normale.

Ce qu'il faut comprendre :
- une cubemap represente un environnement distant ;
- elle utilise une direction 3D plutot que des UV 2D classiques ;
- c'est un bon bonus visuel si le projet principal est deja solide.

Sources principales :
- `OpenGL TP - Cube mapping - env map - partie 01.pdf`

### 11. Instancing et rendu de scene avance

L'instancing est presente comme optimisation pour dessiner plusieurs instances d'un meme mesh.

Notions vues :
- cout des draw calls ;
- groupement des instances d'un meme mesh ;
- donnees par instance ;
- buffers de transformation ou parametres par instance ;
- `glVertexAttribDivisor` ;
- `glDrawElementsInstanced` ;
- `glDrawElementsBaseVertex`.

Ce qu'il faut comprendre :
- l'instancing n'est utile que si plusieurs objets partagent la meme geometrie ;
- il faut distinguer attributs par sommet et attributs par instance ;
- pour le projet, c'est optionnel et doit rester simple : repetitions d'arbres, cubes, rochers, lampes ou elements decoratifs.

Sources principales :
- `OpenGL moderne -  Rendu de scène avancé et instancing.pdf`

## Contraintes pour le futur projet

### Autorise

- C++.
- OpenGL.
- GLUT/freeglut pour la fenetre et les callbacks, car GLUT est cite dans les TD.
- GLEW si necessaire pour charger les fonctions OpenGL modernes, car il est mentionne dans le TD OpenGL moderne.
- GLM pour matrices/vecteurs, car il apparait dans les supports.
- Une classe type `GLShader` pour compiler/linker les shaders, car le TD moderne suppose son usage.
- `stb` seulement pour charger des images/textures, car il apparait dans les TD textures/cubemap.
- Shaders GLSL simples : vertex shader et fragment shader.
- Geometries creees a la main dans le code, ou donnees simples fournies sous forme de tableaux.

### A eviter / ne pas utiliser sans validation

- Assimp ou chargeur de scene/modele complet.
- SDL, SFML, GLFW si GLUT/freeglut suffit au cadre du cours.
- Moteurs 3D ou frameworks haut niveau.
- Bibliotheques de scene graph.
- Bibliotheques PBR completes.
- Systeme ECS.
- Import automatique de scenes complexes.
- Abstractions qui cachent VBO/IBO/VAO, shaders, uniforms ou matrices.
- Ray tracing, compute shaders, deferred rendering, shadow mapping avance, post-processing lourd, sauf demande explicite du professeur.

## Reflexes de code attendus

Pour un projet conforme aux TD, le code devrait suivre cette logique :

1. Initialiser une fenetre GLUT/freeglut.
2. Initialiser OpenGL moderne si necessaire avec GLEW.
3. Compiler et linker les shaders avec une classe type `GLShader`.
4. Definir les donnees de mesh : positions, normales, couleurs et/ou UV.
5. Creer VBO, IBO/EBO et VAO.
6. Configurer les attributs avec `glVertexAttribPointer`.
7. Construire les matrices model, view et projection cote C++ ou avec GLM.
8. Envoyer les matrices et parametres globaux via uniforms.
9. Activer `GL_DEPTH_TEST` pour le rendu 3D.
10. Activer `GL_CULL_FACE` seulement si l'orientation des triangles est maitrisee.
11. Dessiner avec `glDrawArrays` ou `glDrawElements`.
12. Calculer l'illumination dans le fragment shader.
13. Ajouter textures, gamma, cubemap ou instancing seulement apres un rendu 3D de base fonctionnel.

## Idees de projet compatibles TD

Idees raisonnables dans le cadre du cours :

- petite scene 3D composee d'objets simples modelises a la main ;
- salle, couloir, ville basse-poly, terrain simple ou systeme solaire simplifie ;
- camera controllable au clavier/souris via transformations simples ;
- objets avec materiaux Phong ou Blinn-Phong ;
- une ou plusieurs lumieres ;
- textures simples sur murs, sol, objets ou ciel ;
- skybox/cubemap comme bonus ;
- instancing optionnel pour repeter des objets identiques ;
- animation simple par rotation, translation periodique ou variation d'uniform.

Idee de structure minimale :

- `main.cpp` : initialisation GLUT, callbacks, boucle de rendu.
- `Shader` / `GLShader` : chargement, compilation, linkage, uniforms.
- `Mesh` simple : VAO, VBO, EBO, nombre d'indices.
- `Material` simple : couleurs ambient/diffuse/specular, shininess, texture optionnelle.
- Shaders GLSL : un vertex shader MVP + normales, un fragment shader Blinn-Phong.

## Rattachement rapide notions -> sources

| Notion | Sources |
| --- | --- |
| Primitives, couleurs, OpenGL classique | `Introduction à OpenGL - TD(1).pdf` |
| Face culling | `Introduction à OpenGL - TD(1).pdf`, `OpenGL - passage 2D vers 3D.pdf`, `OpenGL - TP OpenGL moderne 02 - rendu 3D simple.pdf` |
| Shaders et uniforms | `TD OpenGL moderne 4A partie 01.pdf`, `OpenGL - passage 2D vers 3D.pdf`, `OpenGL - TP Transformations.pdf` |
| Pipeline GPU | `Quelques précisions sur le pipeline OpenGL.pdf` |
| VBO / IBO / EBO / VAO | `TD OpenGL moderne 4A partie 01.pdf`, `OpenGL moderne -  Rendu de scène avancé et instancing.pdf` |
| Matrices et coordonnees homogenes | `OpenGL - TP Transformations.pdf`, `OpenGL - passage 2D vers 3D.pdf`, `Complement TP OpenGL - Transformations et Projections.pdf` |
| Projection orthographique/perspective | `OpenGL - TP Transformations.pdf`, `Complement TP OpenGL - Transformations et Projections.pdf`, `OpenGL - TP OpenGL moderne 02 - rendu 3D simple.pdf` |
| Cube 3D, depth test, normales | `OpenGL - TP OpenGL moderne 02 - rendu 3D simple.pdf` |
| Textures, sampler, UV | `OpenGL - TP  Textures-2.pdf` |
| Gamma et sRGB | `OpenGL - TP OpenGL moderne - 05 - gamma et ambient simple-2.pdf` |
| Phong / Blinn-Phong | `OpenGL - TP illumination - partie 01.pdf`, `OpenGL moderne  - Phong revu et Introduction au PBR.pdf` |
| Cubemap / environment mapping | `OpenGL TP - Cube mapping - env map - partie 01.pdf` |
| Instancing | `OpenGL moderne -  Rendu de scène avancé et instancing.pdf` |

## Regle de decision pour les futures generations de code

Avant d'ajouter une fonctionnalite, verifier :

1. Est-ce que la notion existe dans cette memoire ?
2. Est-ce qu'elle est presente dans au moins un PDF source ?
3. Est-ce qu'elle peut etre implementee avec C++, OpenGL, GLUT/freeglut, GLEW, GLM, `GLShader` et eventuellement `stb` ?
4. Est-ce qu'elle laisse visibles les notions importantes du cours : shaders, uniforms, matrices, VBO/IBO/VAO, draw calls ?

Si la reponse est non, la fonctionnalite doit etre simplifiee ou remplacee par une technique vue dans les TD.

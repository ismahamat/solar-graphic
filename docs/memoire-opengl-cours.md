# Memoire OpenGL Cours pour le projet C++

Cette archive complete `docs/memoire-opengl-td.md`. Les TD restent la reference operationnelle pour ce qu'il faut coder. Ce fichier sert plutot a comprendre les raisons theoriques et pratiques derriere les choix OpenGL : pipeline, contexte, framebuffer, shaders, GLSL, buffers, matrices, uniforms, UBO et textures.

Regle d'utilisation : pour le futur projet C++, une notion presente ici peut aider a expliquer ou structurer le code, mais elle ne doit pas automatiquement devenir une fonctionnalite a implementer. Les choix de code doivent rester compatibles avec les TD et avec le cadre C++ / OpenGL / GLUT.

## Sources analysees

Les supports viennent du dossier `/Users/ismahamat/Downloads/Cours Computer G`.

| PDF | Role dans la comprehension |
| --- | --- |
| `OpenGL - cours partie 01.pdf` | Cours principal : historique, role d'OpenGL, contexte, machine a etat, framebuffer, viewport, primitives, GPU, depth/stencil, buffers, pipeline. |
| `OpenGL - presentation partie 02.pdf` | Cours GLSL : langage de shaders, types, vecteurs, matrices, structures, textures, variables, compilation et linkage. |
| `OpenGL - Passage à OpenGL 3.x.pdf` | Passage a OpenGL 3.x : entrees/sorties de shaders, uniforms, UBO, textures modernes, nouveautes du pipeline. |
| `Complement TP OpenGL - Transformations et Projections.pdf` | Rappels mathematiques : espaces de coordonnees, matrices monde/vue/projection, clipping, projection orthographique et perspective. |

## Vision generale d'OpenGL

OpenGL est une API de rendu graphique standardisee. Elle ne remplace pas le systeme d'exploitation, ne cree pas a elle seule une application complete, et ne gere pas toute la logique d'un moteur 3D. Son role principal est de fournir une interface pour envoyer des commandes et donnees graphiques au GPU afin de produire une image.

Points importants :
- OpenGL est historiquement developpe en C, mais utilisable depuis C++.
- OpenGL depend d'un contexte graphique cree par la plateforme ou par une bibliotheque de fenetrage.
- GLUT/freeglut sert dans le cadre du cours a creer une fenetre, gerer les callbacks et lancer la boucle principale.
- OpenGL fonctionne comme une machine a etat : une option activee ou un objet lie reste actif tant qu'on ne change pas cet etat.
- Une erreur classique est d'oublier qu'un `glBind*`, un `glEnable` ou un parametre de texture modifie un etat global du contexte.

Pour le projet, il faut donc garder une organisation claire :
- initialisation du contexte ;
- creation des ressources OpenGL ;
- configuration des etats globaux utiles ;
- rendu a chaque frame ;
- liberation des ressources si le projet le prevoit.

## Contexte, fenetre et framebuffer

OpenGL dessine dans un framebuffer. Le framebuffer contient plusieurs buffers possibles :
- color buffer : image visible ou rendue hors ecran ;
- depth buffer : profondeur des fragments ;
- stencil buffer : masque de controle avance ;
- eventuellement d'autres buffers selon la configuration.

Dans un programme simple GLUT :
- la fenetre fournit une surface d'affichage ;
- le contexte OpenGL associe les commandes a cette surface ;
- le double buffering evite d'afficher une image en cours de dessin ;
- `glClear` remet a zero les buffers choisis en debut de frame ;
- `glViewport` definit la zone de rendu dans la fenetre.

Notions pratiques :
- `GL_COLOR_BUFFER_BIT` efface la couleur ;
- `GL_DEPTH_BUFFER_BIT` efface la profondeur ;
- `glClearColor` definit la couleur d'effacement ;
- `glViewport(0, 0, width, height)` doit etre mis a jour quand la fenetre change de taille ;
- le depth buffer doit etre demande a la creation de la fenetre si on veut utiliser `GL_DEPTH_TEST`.

## Pipeline graphique

Le pipeline transforme des donnees de sommets en pixels visibles.

Progression simplifiee :
1. Le CPU prepare les donnees : positions, normales, couleurs, UV, indices, matrices.
2. Les donnees sont envoyees ou referencees sur le GPU via des buffers.
3. Le vertex shader traite chaque sommet.
4. Les primitives sont assemblees : points, lignes, triangles.
5. Le clipping elimine ou coupe ce qui sort du volume visible.
6. La rasterization convertit les primitives projetees en fragments.
7. Le fragment shader calcule la couleur de chaque fragment.
8. Les tests du framebuffer decident si le fragment devient un pixel visible.

Tests et operations importants :
- scissor test : limite une zone de dessin ;
- stencil test : accepte/refuse selon un masque ;
- depth test : accepte/refuse selon la profondeur ;
- blending : melange la nouvelle couleur avec celle deja presente ;
- dither et operations finales : corrections ou conversions de sortie.

Pour le projet, les deux etats les plus importants sont :
- `GL_DEPTH_TEST` pour un rendu 3D coherent ;
- `GL_CULL_FACE` seulement si l'orientation des triangles est maitrisee.

## OpenGL classique vs OpenGL moderne

Le cours montre une evolution importante.

OpenGL classique :
- envoi des vertices un par un ;
- fonctions fixes comme `glVertex`, `glColor`, `glMatrixMode`, `glRotatef` ;
- pipeline fixe plus simple a apprendre ;
- moins adapte aux GPU modernes.

OpenGL moderne :
- donnees stockees dans des buffers GPU ;
- shaders programmables ;
- attributs de sommets explicites ;
- matrices envoyees en uniforms ;
- VAO/VBO/EBO pour organiser la geometrie ;
- meilleure correspondance avec le fonctionnement parallele du GPU.

Conclusion pour le projet :
- comprendre OpenGL classique aide a comprendre l'historique et les etats ;
- le code final doit privilegier les shaders, VBO, EBO/IBO et VAO ;
- eviter de construire le projet autour de `glBegin/glEnd` si le rendu moderne est attendu.

## GLSL et shaders

GLSL est le langage de shader d'OpenGL. Sa syntaxe est proche du C, mais il s'execute sur le GPU et suit les contraintes du pipeline graphique.

Elements de base :
- un shader contient une fonction `main()`;
- un vertex shader calcule au minimum `gl_Position`;
- un fragment shader calcule la couleur de sortie ;
- les versions GLSL dependent de la version OpenGL ciblee ;
- OpenGL ES utilise ESSL, proche de GLSL mais avec certaines contraintes de precision.

Types utiles :
- scalaires : `float`, `int`, `bool` ;
- vecteurs : `vec2`, `vec3`, `vec4`, `ivec*`, `bvec*` ;
- matrices : `mat2`, `mat3`, `mat4` ;
- samplers : `sampler2D`, `samplerCube` ;
- structures : regroupement de valeurs logiques, par exemple un materiau ou une lumiere.

Operations GLSL utiles :
- constructeurs de vecteurs et matrices ;
- swizzling : acces aux composantes `.x`, `.y`, `.z`, `.w` ou `.r`, `.g`, `.b`, `.a` ;
- fonctions mathematiques : `dot`, `cross`, `normalize`, `reflect`, `pow`, `max`, `min`, `clamp` ;
- echantillonnage de texture avec `texture()`.

Variables de shader :
- attributs/entrees : donnees venant des buffers de sommets ;
- sorties du vertex shader : valeurs interpolees vers le fragment shader ;
- uniforms : donnees constantes pendant un draw call ;
- samplers : acces aux textures.

Compilation et linkage :
- un shader object est compile ;
- plusieurs shaders sont attaches a un shader program ;
- le program est linke ;
- il faut lire les logs de compilation/linkage en cas d'erreur ;
- le program actif est choisi avec `glUseProgram`.

## Donnees GPU et buffers

Le cours insiste sur le fait que les GPU modernes travaillent efficacement quand les donnees sont en memoire graphique.

Objets importants :
- VBO : buffer de donnees de sommets ;
- EBO/IBO : buffer d'indices ;
- VAO : objet qui memorise la configuration des attributs ;
- texture object : ressource image cote GPU ;
- UBO : buffer d'uniforms partageables entre shaders ou objets.

Bonnes pratiques pratiques :
- envoyer les donnees statiques une fois avec `glBufferData` ;
- reutiliser les buffers a chaque frame ;
- eviter les transferts CPU/GPU inutiles dans la boucle de rendu ;
- utiliser des indices pour limiter la duplication de sommets ;
- garder un format de vertex clair : position, normale, UV, couleur si utile.

Attributs de sommets :
- `glVertexAttribPointer` decrit comment lire une donnee dans le VBO ;
- `glEnableVertexAttribArray` active l'attribut ;
- le stride et l'offset doivent correspondre exactement a la structure des donnees ;
- un mauvais offset donne souvent des objets deformes ou des couleurs/normales incoherentes.

## Matrices, camera et projections

Les cours et complements rappellent que l'image finale vient d'une chaine de changements de repere.

Espaces courants :
- local/object space : coordonnees propres a l'objet ;
- world space : objet place dans la scene ;
- view/camera space : scene exprimee relativement a la camera ;
- clip space : espace apres projection ;
- normalized device coordinates : coordonnees normalisees apres division perspective ;
- viewport/screen space : coordonnees converties vers les pixels.

Matrices principales :
- model/world matrix : place, oriente et redimensionne l'objet ;
- view matrix : represente la camera ;
- projection matrix : convertit vers le volume visible ;
- MVP : combinaison frequente `projection * view * model`.

Projection orthographique :
- conserve les tailles relatives ;
- utile pour 2D, UI, vues techniques ou rendus sans perspective.

Projection perspective :
- simule la diminution apparente avec la profondeur ;
- depend du champ de vision, du ratio largeur/hauteur et des plans near/far ;
- indispensable pour une scene 3D visuellement naturelle.

Convention importante :
- OpenGL suit une convention de matrices colonnes ;
- le stockage memoire colonne par colonne peut surprendre ;
- l'ordre des multiplications doit etre coherent avec cette convention ;
- GLM est utile, mais il faut comprendre les matrices envoyees au shader.

## Uniforms et UBO

Les uniforms classiques servent a transmettre des donnees globales a un shader.

Exemples d'uniforms utiles :
- `u_worldMatrix` ;
- `u_viewMatrix` ;
- `u_projectionMatrix` ;
- position de camera ;
- position/couleur de lumiere ;
- coefficients de materiau ;
- entier de sampler de texture.

Avec les uniforms classiques :
- on recupere souvent une location avec `glGetUniformLocation` ;
- on envoie une matrice avec `glUniformMatrix4fv` ;
- on envoie des vecteurs/floats/ints avec les variantes `glUniform*` ;
- la valeur appartient au shader program actif.

UBO :
- UBO signifie Uniform Buffer Object ;
- c'est un buffer OpenGL de type `GL_UNIFORM_BUFFER` ;
- il permet de regrouper plusieurs uniforms dans un uniform block ;
- il peut etre attache a un binding point avec `glBindBufferBase` ;
- plusieurs shaders peuvent partager les memes donnees globales, par exemple matrices de camera.

Attention :
- les UBO sont plus modernes et utiles pour des scenes avec plusieurs objets/shaders ;
- leur layout memoire impose des regles d'alignement ;
- pour le projet, les uniforms classiques suffisent probablement ;
- documenter UBO est utile, mais l'implementer n'est pas obligatoire.

## Textures

Les textures sont des ressources image stockees cote GPU et consultees depuis les shaders.

Concepts :
- une image chargee depuis le disque est une donnee CPU ;
- une texture OpenGL est une ressource GPU ;
- un sampler GLSL permet de lire la texture ;
- les coordonnees UV indiquent ou lire dans l'image ;
- le filtrage controle l'interpolation ;
- le wrapping controle le comportement hors de `[0, 1]`.

Evolution GLSL/OpenGL :
- les anciens shaders utilisaient des fonctions comme `texture2D()` ou `textureCube()` ;
- les versions modernes utilisent plutot `texture()` avec le sampler adapte ;
- `sampler2D` sert aux textures 2D ;
- `samplerCube` sert aux cubemaps.

Pour le projet :
- utiliser des textures simples seulement si le rendu de base fonctionne ;
- utiliser `stb` pour charger les images si necessaire ;
- ne pas masquer la logique OpenGL derriere une bibliotheque de materials trop haut niveau.

## Contraintes pour le projet

Notions utiles a appliquer :
- machine a etat OpenGL ;
- contexte GLUT/freeglut ;
- framebuffer, color buffer et depth buffer ;
- viewport et resize ;
- vertex shader et fragment shader ;
- GLSL simple ;
- VBO, EBO/IBO et VAO ;
- uniforms de matrices et parametres ;
- matrices model, view, projection ;
- textures simples ;
- depth test et culling controle.

Notions a garder comme contexte ou bonus :
- stencil buffer ;
- blending avance ;
- UBO ;
- texture cube ;
- nouveautes avancees du pipeline OpenGL 3.x ;
- rendu sans attributs ;
- geometry shader ;
- layouts complexes de buffers.

Notions a eviter pour rester dans le cadre :
- moteur 3D ;
- scene graph complet ;
- importeur de scene avance ;
- PBR complet ;
- deferred rendering ;
- shadow mapping complexe ;
- compute shader ;
- ray tracing.

## Lien avec l'archive TD

`docs/memoire-opengl-td.md` reste la reference principale pour decider ce qui sera code.

Cette archive cours sert a :
- comprendre pourquoi les TD demandent shaders, buffers, uniforms et matrices ;
- retrouver le vocabulaire theorique du professeur ;
- justifier les choix d'architecture simples du futur projet ;
- eviter d'utiliser une abstraction externe qui cacherait les notions du cours.

Regle de decision :
1. Si une notion est dans les TD, elle est directement utilisable.
2. Si une notion est seulement dans les cours, elle peut servir d'explication ou de bonus simple.
3. Si une notion n'est ni dans les TD ni dans les cours, elle est hors cadre par defaut.
4. Si une technique avancee complique fortement le projet, preferer une version plus simple qui montre clairement les bases OpenGL.

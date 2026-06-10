#include <GL/glew.h>
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/freeglut.h>
#endif

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Camera.h"
#include "Fbo.h"
#include "Mesh.h"
#include "ObjLoader.h"
#include "Shader.h"
#include "Texture.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

struct Planet {
    Mesh mesh;
    std::string name;
    glm::vec3 basePosition;
    glm::vec3 scale;
    float orbitSpeed = 0.0f;
    float selfSpeed = 0.0f;
    float tiltX = 0.0f;
    float tiltZ = 0.0f;
    int parent = -1;
    int renderMode = 0;
    bool sun = false;
};

static int g_width = 1280;
static int g_height = 720;
static float g_lastTime = 0.0f;
static bool g_keys[256] = {};
static bool g_mouseDown = false;
static int g_lastMouseX = 0;
static int g_lastMouseY = 0;

static Camera g_camera;
static Shader g_objectShader;
static Shader g_skyShader;
static Shader g_screenShader;
static Fbo g_fbo;
static GLuint g_skyboxTex = 0;
static GLuint g_skyVbo = 0;
static std::vector<Planet> g_planets;

static void cleanup();

static void checkGl(const char* place) {
    GLenum err = glGetError();
    if (err != GL_NO_ERROR) {
        std::cerr << "Erreur OpenGL apres " << place << ": " << err << "\n";
    }
}

static glm::mat4 g_view(1.0f);
static glm::mat4 g_projection(1.0f);
static glm::vec3 g_cameraPos(0.0f);

static void updateCameraData() {
    g_view = g_camera.view();
    g_projection = glm::perspective(glm::radians(55.0f), (float)g_width / (float)g_height, 0.1f, 200.0f);
    g_cameraPos = g_camera.orbit ? glm::vec3(glm::inverse(g_view)[3]) : g_camera.position;
}

static void sendCameraUniforms(const Shader& shader) {
    shader.setMat4("u_view", g_view);
    shader.setMat4("u_projection", g_projection);
    shader.setVec3("u_cameraPos", g_cameraPos);
}

static int addPlanet(const std::string& name, const std::string& path, glm::vec3 pos, glm::vec3 scale,
                     float orbitSpeed, float selfSpeed, bool sun, int renderMode,
                     int parent = -1, float tiltX = 0.0f, float tiltZ = 0.0f) {
    Planet p;
    p.name = name;
    p.basePosition = pos;
    p.scale = scale;
    p.orbitSpeed = orbitSpeed;
    p.selfSpeed = selfSpeed;
    p.parent = parent;
    p.renderMode = renderMode;
    p.tiltX = tiltX;
    p.tiltZ = tiltZ;
    p.sun = sun;

    if (!loadObjMesh(path, p.mesh)) {
        std::cerr << "Modele rate: " << path << "\n";
        return -1;
    }

    g_planets.push_back(std::move(p));
    return static_cast<int>(g_planets.size()) - 1;
}

static void initSkybox() {
    float cube[] = {
        -1,-1,-1,  1,-1,-1,  1, 1,-1,  1, 1,-1, -1, 1,-1, -1,-1,-1,
        -1,-1, 1,  1,-1, 1,  1, 1, 1,  1, 1, 1, -1, 1, 1, -1,-1, 1,
        -1, 1, 1, -1, 1,-1, -1,-1,-1, -1,-1,-1, -1,-1, 1, -1, 1, 1,
         1, 1, 1,  1, 1,-1,  1,-1,-1,  1,-1,-1,  1,-1, 1,  1, 1, 1,
        -1,-1,-1,  1,-1,-1,  1,-1, 1,  1,-1, 1, -1,-1, 1, -1,-1,-1,
        -1, 1,-1,  1, 1,-1,  1, 1, 1,  1, 1, 1, -1, 1, 1, -1, 1,-1
    };

    glGenBuffers(1, &g_skyVbo);
    glBindBuffer(GL_ARRAY_BUFFER, g_skyVbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cube), cube, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    g_skyboxTex = loadCubemap({
        "assets/cubemap/right.ppm",
        "assets/cubemap/left.ppm",
        "assets/cubemap/top.ppm",
        "assets/cubemap/bottom.ppm",
        "assets/cubemap/front.ppm",
        "assets/cubemap/back.ppm"
    });
}

static glm::vec3 planetPosition(int index, float t) {
    const Planet& p = g_planets[index];
    float angle = t * p.orbitSpeed;
    glm::vec3 local(
        p.basePosition.x * std::cos(angle) - p.basePosition.z * std::sin(angle),
        p.basePosition.y,
        p.basePosition.x * std::sin(angle) + p.basePosition.z * std::cos(angle)
    );

    if (p.parent >= 0) {
        return planetPosition(p.parent, t) + local;
    }
    return local;
}

static glm::vec3 atmosphereColorFor(const std::string& name) {
    if (name == "Terre") return glm::vec3(0.38f, 0.62f, 1.0f);
    if (name == "Venus") return glm::vec3(1.0f, 0.72f, 0.38f);
    if (name == "Mars") return glm::vec3(0.95f, 0.38f, 0.20f);
    if (name == "Jupiter") return glm::vec3(0.70f, 0.62f, 0.50f);
    if (name == "Saturne") return glm::vec3(0.90f, 0.76f, 0.54f);
    if (name == "Uranus") return glm::vec3(0.48f, 0.95f, 1.0f);
    if (name == "Neptune") return glm::vec3(0.30f, 0.48f, 1.0f);
    return glm::vec3(0.35f, 0.48f, 0.82f);
}

static float atmosphereStrengthFor(const std::string& name) {
    if (name == "Terre") return 0.44f;
    if (name == "Venus") return 0.62f;
    if (name == "Mars") return 0.20f;
    if (name == "Jupiter" || name == "Saturne") return 0.16f;
    if (name == "Uranus" || name == "Neptune") return 0.26f;
    if (name == "Mercure" || name == "Lune" || name == "Anneau Saturne") return 0.0f;
    return 0.10f;
}

static float specularBoostFor(const std::string& name) {
    if (name == "Terre") return 1.30f;
    if (name == "Uranus" || name == "Neptune") return 0.55f;
    if (name == "Lune") return 0.20f;
    return 0.0f;
}

static void drawSkybox() {
    glDisable(GL_CULL_FACE);
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_LEQUAL);
    g_skyShader.use();
    sendCameraUniforms(g_skyShader);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, g_skyboxTex);
    g_skyShader.setInt("u_skybox", 0);
    glBindBuffer(GL_ARRAY_BUFFER, g_skyVbo);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glDisableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);
    glEnable(GL_CULL_FACE);
}

static void drawPlanets(float t) {
    g_objectShader.use();
    sendCameraUniforms(g_objectShader);
    g_objectShader.setVec3("u_lightPos", glm::vec3(0.0f));
    g_objectShader.setVec3("u_lightColor", glm::vec3(1.0f, 0.86f, 0.58f));
    g_objectShader.setVec3("u_ambientTop", glm::vec3(0.09f, 0.11f, 0.18f));
    g_objectShader.setVec3("u_ambientBottom", glm::vec3(0.015f, 0.012f, 0.018f));

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_CUBE_MAP, g_skyboxTex);
    g_objectShader.setInt("u_skybox", 1);

    for (int i = 0; i < static_cast<int>(g_planets.size()); ++i) {
        const Planet& p = g_planets[i];
        bool transparent = p.name == "Anneau Saturne";
        glm::mat4 model(1.0f);
        glm::vec3 pos = planetPosition(i, t);

        model = glm::translate(model, pos);
        model = glm::rotate(model, p.tiltX, glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::rotate(model, p.tiltZ, glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::rotate(model, t * p.selfSpeed, glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::scale(model, p.scale);

        g_objectShader.setMat4("u_model", model);
        g_objectShader.setVec3("u_matAmbient", p.mesh.material.ambient);
        g_objectShader.setVec3("u_matDiffuse", p.mesh.material.diffuse);
        g_objectShader.setVec3("u_matSpecular", p.mesh.material.specular);
        g_objectShader.setFloat("u_shininess", p.mesh.material.shininess);
        g_objectShader.setInt("u_isSun", p.sun ? 1 : 0);
        g_objectShader.setInt("u_renderMode", p.renderMode);
        g_objectShader.setFloat("u_time", t);
        g_objectShader.setVec3("u_atmosphereColor", atmosphereColorFor(p.name));
        g_objectShader.setFloat("u_atmosphereStrength", atmosphereStrengthFor(p.name));
        g_objectShader.setFloat("u_specularBoost", specularBoostFor(p.name));
        g_objectShader.setInt("u_useTexture", p.mesh.material.hasDiffuseTexture ? 1 : 0);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, p.mesh.diffuseTex);
        g_objectShader.setInt("u_diffuseTex", 0);
        if (transparent) {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDisable(GL_CULL_FACE);
        }
        p.mesh.draw();
        if (transparent) {
            glDisable(GL_BLEND);
            glEnable(GL_CULL_FACE);
        }
    }
}

static void display() {
    float now = glutGet(GLUT_ELAPSED_TIME) * 0.001f;
    float dt = now - g_lastTime;
    g_lastTime = now;

    for (int i = 0; i < 256; ++i) {
        if (g_keys[i]) g_camera.move((char)i, dt);
    }
    g_camera.updateOrbit(dt);
    updateCameraData();

    g_fbo.bind();
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glClearColor(0.004f, 0.005f, 0.012f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    drawSkybox();
    drawPlanets(now);

    g_fbo.unbind();
    glViewport(0, 0, g_width, g_height);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glClear(GL_COLOR_BUFFER_BIT);

    g_screenShader.use();
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_fbo.color);
    g_screenShader.setInt("u_scene", 0);
    g_screenShader.setFloat("u_exposure", 1.05f);
    g_screenShader.setFloat("u_vignette", 0.32f);
    g_fbo.drawQuad();

    glutSwapBuffers();
    glutPostRedisplay();
}

static void reshape(int w, int h) {
    g_width = w > 1 ? w : 1;
    g_height = h > 1 ? h : 1;
    g_fbo.create(g_width, g_height);
}

static void keyDown(unsigned char key, int, int) {
    if (key == 27) {
#ifdef __APPLE__
        cleanup();
        std::exit(0);
#else
        glutLeaveMainLoop();
#endif
        return;
    }
    if (key == 'o') {
        g_camera.orbit = !g_camera.orbit;
    }
    g_keys[key] = true;
}

static void keyUp(unsigned char key, int, int) {
    g_keys[key] = false;
}

static void mouseButton(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        g_mouseDown = (state == GLUT_DOWN);
        g_lastMouseX = x;
        g_lastMouseY = y;
    }
}

static void mouseMove(int x, int y) {
    if (!g_mouseDown || g_camera.orbit) return;
    g_camera.rotate((float)(x - g_lastMouseX), (float)(y - g_lastMouseY));
    g_lastMouseX = x;
    g_lastMouseY = y;
}

static bool init() {
    glewExperimental = GL_TRUE;
    GLenum glewStatus = glewInit();
    glGetError();
    if (glewStatus != GLEW_OK) {
        std::cerr << "GLEW: " << glewGetErrorString(glewStatus) << "\n";
        return false;
    }

    std::cout << "OpenGL: " << glGetString(GL_VERSION) << "\n";
    if (!g_objectShader.load("shaders/object.vert", "shaders/object.frag")) return false;
    if (!g_skyShader.load("shaders/skybox.vert", "shaders/skybox.frag")) return false;
    if (!g_screenShader.load("shaders/screen.vert", "shaders/screen.frag")) return false;

    if (!g_fbo.create(g_width, g_height)) return false;
    initSkybox();

    bool ok = true;
    int sun = addPlanet("Soleil", "assets/models/sun.obj", glm::vec3(0.0f), glm::vec3(1.55f), 0.0f, 0.35f, true, 0);
    int mercury = addPlanet("Mercure", "assets/models/mercury.obj", glm::vec3(2.7f, 0.0f, 0.0f), glm::vec3(0.23f), 0.82f, 1.7f, false, 1);
    int venus = addPlanet("Venus", "assets/models/venus.obj", glm::vec3(3.7f, 0.0f, 0.0f), glm::vec3(0.42f), 0.55f, 0.8f, false, 0);
    int earth = addPlanet("Terre", "assets/models/earth.obj", glm::vec3(5.1f, 0.0f, 0.0f), glm::vec3(0.50f), 0.38f, 1.45f, false, 0, -1, 0.0f, glm::radians(12.0f));
    int moon = addPlanet("Lune", "assets/models/moon.obj", glm::vec3(0.85f, 0.0f, 0.0f), glm::vec3(0.15f), 1.85f, 0.6f, false, 2, earth);
    int mars = addPlanet("Mars", "assets/models/mars.obj", glm::vec3(6.8f, 0.0f, 0.0f), glm::vec3(0.36f), 0.27f, 1.0f, false, 0);
    int jupiter = addPlanet("Jupiter", "assets/models/jupiter.obj", glm::vec3(9.4f, 0.0f, 0.0f), glm::vec3(0.95f), 0.16f, 0.75f, false, 0);
    int saturn = addPlanet("Saturne", "assets/models/saturn.obj", glm::vec3(12.6f, 0.0f, 0.0f), glm::vec3(0.78f), 0.11f, 0.7f, false, 0, -1, 0.0f, glm::radians(18.0f));
    int ring = addPlanet("Anneau Saturne", "assets/models/saturn_ring.obj", glm::vec3(0.0f), glm::vec3(1.15f), 0.0f, 0.0f, false, 1, saturn, glm::radians(24.0f), glm::radians(18.0f));
    int uranus = addPlanet("Uranus", "assets/models/uranus.obj", glm::vec3(15.4f, 0.0f, 0.0f), glm::vec3(0.62f), 0.075f, 0.45f, false, 2, -1, 0.0f, glm::radians(70.0f));
    int neptune = addPlanet("Neptune", "assets/models/neptune.obj", glm::vec3(17.8f, 0.0f, 0.0f), glm::vec3(0.60f), 0.055f, 0.5f, false, 0);
    ok = sun >= 0 && mercury >= 0 && venus >= 0 && earth >= 0 && moon >= 0 && mars >= 0 &&
         jupiter >= 0 && saturn >= 0 && ring >= 0 && uranus >= 0 && neptune >= 0;

    checkGl("init");
    return ok;
}

static void cleanup() {
    for (Planet& p : g_planets) p.mesh.destroy();
    g_objectShader.destroy();
    g_skyShader.destroy();
    g_screenShader.destroy();
    g_fbo.destroy();
    if (g_skyboxTex != 0) glDeleteTextures(1, &g_skyboxTex);
    if (g_skyVbo != 0) glDeleteBuffers(1, &g_skyVbo);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(g_width, g_height);
#ifndef __APPLE__
    glutInitContextVersion(3, 3);
#endif
    glutCreateWindow("Projet OpenGL M1 - Systeme solaire");

    if (!init()) {
        cleanup();
        return 1;
    }

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyDown);
    glutKeyboardUpFunc(keyUp);
    glutMouseFunc(mouseButton);
    glutMotionFunc(mouseMove);
#ifndef __APPLE__
    glutCloseFunc(cleanup);
#endif

    std::cout << "Touches: WASD deplacement, Q/E haut-bas, souris pour regarder, O orbite, ESC quitter\n";
    glutMainLoop();
    cleanup();
    return 0;
}

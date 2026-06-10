#include "ObjLoader.h"

#include "../external/tiny_obj_loader.h"
#include "Texture.h"

#include <glm/glm.hpp>
#include <iostream>
#include <map>
#include <tuple>

static std::string directoryOf(const std::string& path) {
    size_t slash = path.find_last_of("/\\");
    if (slash == std::string::npos) return "";
    return path.substr(0, slash + 1);
}

static glm::vec3 readVec3(const tinyobj::real_t* v) {
    return glm::vec3(static_cast<float>(v[0]), static_cast<float>(v[1]), static_cast<float>(v[2]));
}

bool loadObjMesh(const std::string& objPath, Mesh& mesh) {
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    std::string warn;
    std::string err;

    std::string baseDir = directoryOf(objPath);
    bool ok = tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, objPath.c_str(), baseDir.c_str(), true);
    if (!warn.empty()) std::cerr << warn << "\n";
    if (!err.empty()) std::cerr << err << "\n";
    if (!ok) {
        std::cerr << "Echec chargement OBJ: " << objPath << "\n";
        return false;
    }

    std::map<std::tuple<int, int, int>, unsigned int> known;
    int chosenMaterial = -1;

    for (const auto& shape : shapes) {
        size_t indexOffset = 0;
        for (size_t f = 0; f < shape.mesh.num_face_vertices.size(); ++f) {
            int fv = shape.mesh.num_face_vertices[f];
            if (fv != 3) {
                indexOffset += static_cast<size_t>(fv);
                continue;
            }

            int matId = shape.mesh.material_ids.empty() ? -1 : shape.mesh.material_ids[f];
            if (chosenMaterial < 0 && matId >= 0) chosenMaterial = matId;

            for (int v = 0; v < fv; ++v) {
                tinyobj::index_t idx = shape.mesh.indices[indexOffset + static_cast<size_t>(v)];
                auto key = std::make_tuple(idx.vertex_index, idx.normal_index, idx.texcoord_index);
                auto it = known.find(key);
                if (it != known.end()) {
                    mesh.indices.push_back(it->second);
                    continue;
                }

                Vertex vert{};
                if (idx.vertex_index >= 0) {
                    int p = 3 * idx.vertex_index;
                    vert.position = readVec3(&attrib.vertices[p]);
                }
                if (idx.normal_index >= 0) {
                    int n = 3 * idx.normal_index;
                    vert.normal = glm::normalize(readVec3(&attrib.normals[n]));
                } else {
                    vert.normal = glm::vec3(0.0f, 1.0f, 0.0f);
                }
                if (idx.texcoord_index >= 0) {
                    int t = 2 * idx.texcoord_index;
                    vert.texcoord = glm::vec2(attrib.texcoords[t], attrib.texcoords[t + 1]);
                }

                unsigned int newIndex = static_cast<unsigned int>(mesh.vertices.size());
                known[key] = newIndex;
                mesh.vertices.push_back(vert);
                mesh.indices.push_back(newIndex);
            }
            indexOffset += static_cast<size_t>(fv);
        }
    }

    if (chosenMaterial >= 0 && chosenMaterial < static_cast<int>(materials.size())) {
        const tinyobj::material_t& m = materials[chosenMaterial];
        mesh.material.ambient = glm::vec3(m.ambient[0], m.ambient[1], m.ambient[2]);
        mesh.material.diffuse = glm::vec3(m.diffuse[0], m.diffuse[1], m.diffuse[2]);
        mesh.material.specular = glm::vec3(m.specular[0], m.specular[1], m.specular[2]);
        mesh.material.shininess = m.shininess > 0.0f ? m.shininess : 32.0f;
        mesh.material.diffuseTexture = m.diffuse_texname;
        if (!mesh.material.diffuseTexture.empty()) {
            mesh.diffuseTex = loadTexture2D(baseDir + mesh.material.diffuseTexture, true);
            mesh.material.hasDiffuseTexture = true;
        }
    }

    if (mesh.diffuseTex == 0) {
        mesh.diffuseTex = makeColorTexture(230, 230, 230);
    }

    return mesh.upload();
}

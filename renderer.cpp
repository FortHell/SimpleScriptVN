#ifndef _WIN32
    // Linux X11 and XWayland
    #include <X11/Xlib.h>
#endif
#ifdef _WIN32
    // Windows
    #include <Windows.h>
#endif

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#ifndef _WIN32
    #include <GL/glx.h>
#endif

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <charconv>
#include <string_view>
#include <array>
#include <thread>
#include <chrono>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "helper.hpp"

std::string loadShader(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Failed to open shader: " << path << std::endl;
        return "";
    }
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

GLuint makeShader(const char* vs, const char* fs) {
    GLuint v = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(v, 1, &vs, nullptr);
    glCompileShader(v);

    GLuint f = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(f, 1, &fs, nullptr);
    glCompileShader(f);

    GLuint p = glCreateProgram();
    glAttachShader(p, v);
    glAttachShader(p, f);
    glLinkProgram(p);

    glDeleteShader(v);
    glDeleteShader(f);
    return p;
}

GLuint loadShaderProgram(const std::string& vertPath, const std::string& fragPath) {
    std::string vertSrc = loadShader(vertPath);
    std::string fragSrc = loadShader(fragPath);
    return makeShader(vertSrc.c_str(), fragSrc.c_str());
}

static const float nearZ = 0.1f;
static const float farZ = 1200.f;

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
};

struct FaceIndex {
    int pos = 0;
    int norm = 0;
};

int parseIntField(std::string_view field) {
    int value = 0;

    if (field.empty()) {
        return 0;
    }

    auto result = std::from_chars(field.data(), field.data() + field.size(), value);

    if (result.ec != std::errc{}) {
        return 0;
    }
    else {
        return value;
    }
}

FaceIndex parseFaceToken(std::string_view token) {
    std::array<std::string_view, 3> fields{};

    for (auto& field : fields) {
        auto slash = token.find('/');
        if (slash == std::string_view::npos) {
            field = token;
            break;
        }
        else {
            field = token.substr(0, slash);
            token.remove_prefix(slash + 1);
        }
    }

    return { parseIntField(fields[0]), parseIntField(fields[2]) };
}

std::vector<Vertex> loadOBJ(const char* path) {
    std::vector<glm::vec3> temp_vertices;
    std::vector<glm::vec3> temp_normals;
    std::vector<Vertex> out_vertices;

    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string type;
        ss >> type;

        if (type == "v") {
            glm::vec3 v;
            ss >> v.x >> v.y >> v.z;
            temp_vertices.push_back(v);
        }
        else if (type == "vn") {
            glm::vec3 n;
            ss >> n.x >> n.y >> n.z;
            temp_normals.push_back(n);
        }
        else if (type == "f") {
            std::vector<FaceIndex> faceVerts;

            std::string vertexData;
            while (ss >> vertexData) {
                faceVerts.push_back(parseFaceToken(vertexData));
            }

            // Fan triangulation for quads and ngons
            for (size_t i = 1; i + 1 < faceVerts.size(); i++) {
                auto emit = [&](FaceIndex vi) {
                    glm::vec3 pos = temp_vertices[vi.pos - 1];
                    glm::vec3 nrm = vi.norm > 0
                        ? temp_normals[vi.norm - 1]
                        : glm::vec3(0, 1, 0);
                    out_vertices.push_back({ pos, nrm });
                };
                emit(faceVerts[0]);
                emit(faceVerts[i]);
                emit(faceVerts[i + 1]);
            }
        }
    }
    return out_vertices;
}

static const float floorVerts[] = {
    // Position            // Normal (Straight Up)
    -5.f, -0.1f, -5.f,     0.0f, 1.0f, 0.0f,
     5.f, -0.1f, -5.f,     0.0f, 1.0f, 0.0f,
     5.f, -0.1f,  5.f,     0.0f, 1.0f, 0.0f,
    -5.f, -0.1f,  5.f,     0.0f, 1.0f, 0.0f
};

static const uint16_t floorIdx[] = { 0, 3, 2, 2, 1, 0 };

double getFpsValue() {
    std::string val = helper::readValue("settings.json", "fpsCap");

    try {
        if (std::stod(val) > 0) {
            std::cout << "Read FPS cap: " << val << "\n";
            return std::stod(val);
        }
    }
    catch (...) {
        std::cerr << "Did not read FPS cap. Invalid value. Defaulting to 120.\n";
    }

    return 120.0;
}

int main() {
    std::setlocale(LC_NUMERIC, "C");
    // GL window
    #ifndef _WIN32
        glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
    #endif

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);
    // Temporary size
    GLFWwindow* win = glfwCreateWindow(100, 100, "SimpleScriptVN", nullptr, nullptr);
    glfwMakeContextCurrent(win);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_FRAMEBUFFER_SRGB);
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_CULL_FACE);
    glfwSwapInterval(0);

    // Shaders
    // Unlit Shader
    GLuint shp_unlit = loadShaderProgram("vertex.glsl", "fragment_unlit.glsl");
    GLint successUnlit;
    glGetProgramiv(shp_unlit, GL_LINK_STATUS, &successUnlit);
    if (!successUnlit) {
        char infoLog[512];
        glGetProgramInfoLog(shp_unlit, 512, NULL, infoLog);
        std::cout << "UNLIT SHADER ERROR: " << infoLog << std::endl;
    }

    GLint mvpLoc = glGetUniformLocation(shp_unlit, "mvp");
    GLint colLoc = glGetUniformLocation(shp_unlit, "objColor");

    // Cube Mesh
    std::vector<Vertex> meshData = loadOBJ("cube.obj");

    std::cout << "Loaded OBJ: " << meshData.size() << " vertices." << std::endl;

    GLuint vao, vbo;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, meshData.size() * sizeof(Vertex), meshData.data(), GL_STATIC_DRAW);

    // Position (Location 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);

    // Normal (Location 1)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);

    // Floor Mesh
    GLuint fvao, fvbo, febo;
    glGenVertexArrays(1, &fvao);
    glBindVertexArray(fvao);

    glGenBuffers(1, &fvbo);
    glBindBuffer(GL_ARRAY_BUFFER, fvbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(floorVerts), floorVerts, GL_STATIC_DRAW);

    // Position Attribute (Location 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Normal Attribute (Location 1)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glGenBuffers(1, &febo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, febo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(floorIdx), floorIdx, GL_STATIC_DRAW);

    const GLFWvidmode* vidmode = glfwGetVideoMode(glfwGetPrimaryMonitor());

    int W = vidmode->width;
    int H = vidmode->height;

    // Bearable size for monitors
    float aspectRatio = (float)W / (float)H;
    int mirrorH = (int)std::floor(vidmode->height * 0.75f);
    int mirrorW = (int)std::floor(mirrorH * aspectRatio);

    // Helpful info
    std::cout << "Window Resolution: " << mirrorW << "x" << mirrorH << "\n\n";

    // Resize to actual resolution
    glfwSetWindowSize(win, mirrorW, mirrorH);
    glfwSetWindowPos(win, mirrorW / 6, mirrorH + mirrorH / 20);

    // FBO + depth
    GLuint fbo, depth;
    glGenFramebuffers(1, &fbo);
    glGenRenderbuffers(1, &depth);
    glBindRenderbuffer(GL_RENDERBUFFER, depth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, W, H);

    // Multisampled FBO (4x MSAA)
    GLuint msaaFBO, msaaColor, msaaDepth;
    glGenFramebuffers(1, &msaaFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Color Buffer (4x Samples)
    glGenRenderbuffers(1, &msaaColor);
    glBindRenderbuffer(GL_RENDERBUFFER, msaaColor);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, 4, GL_SRGB8_ALPHA8, W, H);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, msaaColor);

    // Depth Buffer (4x Samples)
    glGenRenderbuffers(1, &msaaDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, msaaDepth);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, 4, GL_DEPTH24_STENCIL8, W, H);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, msaaDepth);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cout << "MSAA FBO Failed!\n";
    }

    double lastFpsTime = glfwGetTime();
    int frameCount = 0;

    double fpsCap = getFpsValue();

    // main rendering loop
    while (!glfwWindowShouldClose(win)) {
        // Ctrl + Q, close window
        if (glfwGetKey(win, GLFW_KEY_Q) == GLFW_PRESS && (glfwGetKey(win, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS || glfwGetKey(win, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS)) {
            glfwSetWindowShouldClose(win, GLFW_TRUE);
        }

        double frameStart = glfwGetTime();

        glfwPollEvents();

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glEnable(GL_DEPTH_TEST);
        glViewport(0, 0, W, H);
        glClearColor(20.0f/255.0f, 32.0f/255.0f, 43.0f/255.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::quat q(1.0f, 0.0f, 0.0f, 0.0f);
        glm::vec3 p(0.0f, 0.0f, 0.0f);

        glm::mat4 V = glm::mat4(1.0f);
        glm::mat4 P = glm::ortho(0.0f, (float)W, 0.0f, (float)H, -1.0f, 1.0f);

        glUseProgram(shp_unlit);

        // Draw UI panel 1
        glm::mat4 floorM = glm::translate(glm::mat4(1), glm::vec3(960.0f, 550.0f, 0.0f));
        floorM = glm::scale(floorM, glm::vec3(160.0f, 990.0f, 1.0f));
        floorM = glm::rotate(floorM, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        glm::mat4 floorMVP = P * V * floorM;

        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(floorMVP));
        glUniform3f(colLoc, 79.0f/255.0f, 52.0f/255.0f, 87.0f/255.0f);
        glBindVertexArray(fvao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, 0);

        // Draw UI panel 2
        floorM = glm::translate(glm::mat4(1), glm::vec3(960.0f, 550.0f, 0.1f));
        floorM = glm::scale(floorM, glm::vec3(45.0f, 13.0f, 1.0f));
        floorM = glm::rotate(floorM, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        floorMVP = P * V * floorM;

        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(floorMVP));
        glUniform3f(colLoc, 10.0f/255.0f, 10.0f/255.0f, 10.0f/255.0f);
        glBindVertexArray(fvao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, 0);

        // Draw UI panel 3
        floorM = glm::translate(glm::mat4(1), glm::vec3(960.0f, 350.0f, 0.2f));
        floorM = glm::scale(floorM, glm::vec3(45.0f, 13.0f, 1.0f));
        floorM = glm::rotate(floorM, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        floorMVP = P * V * floorM;

        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(floorMVP));
        glUniform3f(colLoc, 10.0f/255.0f, 10.0f/255.0f, 10.0f/255.0f);
        glBindVertexArray(fvao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, 0);

        // Mirror left eye
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glViewport(0, 0, W, H);
        glDisable(GL_DEPTH_TEST);

        glfwSwapBuffers(win);

        double targetTime = frameStart + (1.0 / fpsCap);

        if (targetTime - glfwGetTime() > 0.0015) {
            int micros = (targetTime - glfwGetTime() - 0.0015) * 1000000;
            std::this_thread::sleep_for(std::chrono::microseconds(micros));
        }

        while (glfwGetTime() < targetTime) {}

        ++frameCount;
        double now = glfwGetTime();
        if (now - lastFpsTime >= 1.0) {
            std::cout << "FPS: " << frameCount / (now - lastFpsTime) << "\n";
            frameCount = 0;
            lastFpsTime = now;
        }
    }

    glfwTerminate();
    return 0;
}
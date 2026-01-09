﻿#include <GL/glew.h>
#include <platform/Window.h>
#include <platform/Input.h>
#include <platform/Time.h>
#include <renderer/Shader.h>
#include <renderer/Buffer.h>
#include <renderer/Camera.h>
#include <renderer/Texture.h>
#include <world/ChunkManager.h>
#include <world/Block.h>
#include <mesher/Mesh.h>
#include <iostream>

using namespace cppcraft;

int main() {
    try {
        // 创建窗口
        Window window(800, 600, "cppcraft");

        // 初始化GLEW
        glewExperimental = GL_TRUE;
        GLenum glewError = glewInit();
        if (glewError != GLEW_OK) {
            throw std::runtime_error("Failed to initialize GLEW: " + std::string(reinterpret_cast<const char*>(glewGetErrorString(glewError))));
        }

        // 初始化输入和时间
        Input::init(window.getNativeWindow());
        Time::init();

        // 设置OpenGL状态
        glEnable(GL_DEPTH_TEST);
        glClearColor(0.5f, 0.7f, 1.0f, 1.0f);

        // 创建着色器
        Shader shader;
        const std::string vertexShaderSource = R"(
            #version 330 core
            layout (location = 0) in vec3 aPos;
            layout (location = 1) in vec2 aTexCoord;
            out vec2 TexCoord;
            uniform mat4 uViewProjection;
            void main() {
                gl_Position = uViewProjection * vec4(aPos, 1.0);
                TexCoord = aTexCoord;
            }
        )";

        const std::string fragmentShaderSource = R"(
            #version 330 core
            in vec2 TexCoord;
            out vec4 FragColor;
            uniform sampler2D uTextureAtlas;
            uniform int uBlockId;
            
            // 单个纹理大小（32x32）
            const float TEX_SIZE = 32.0;
            // 图集大小（512x512）
            const float ATLAS_SIZE = 512.0;
            // 纹理在图集中的偏移
            const float TEX_OFFSET = TEX_SIZE / ATLAS_SIZE;
            
            vec2 getBlockTexCoord(int blockId) {
                // 计算纹理在图集中的位置
                int texX = blockId % 4;
                int texY = blockId / 4;
                
                // 返回纹理坐标偏移
                return vec2(texX * TEX_OFFSET, texY * TEX_OFFSET);
            }
            
            void main() {
                // 获取方块的纹理坐标偏移
                vec2 texOffset = getBlockTexCoord(uBlockId);
                
                // 计算最终的纹理坐标（加上纹理在图集中的偏移）
                vec2 finalTexCoord = TexCoord * TEX_OFFSET + texOffset;
                
                // 采样纹理
                FragColor = texture(uTextureAtlas, finalTexCoord);
            }
        )";

        if (!shader.loadFromSource(vertexShaderSource, fragmentShaderSource)) {
            throw std::runtime_error("Failed to load shader");
        }

        // 创建相机
        Camera camera(90.0f, static_cast<float>(window.getWidth()) / window.getHeight(), 0.1f, 1000.0f);
        camera.setPosition(glm::vec3(0.0f, 60.0f, 100.0f));

        // 加载纹理图集
        Texture textureAtlas;
        const std::string texturePath = "assets/textures/ChatGPT_Image_2026骞?鏈?鏃05_06_44.png";
        if (!textureAtlas.loadFromFile(texturePath)) {
            throw std::runtime_error("Failed to load texture atlas: " + texturePath);
        }

        // 创建ChunkManager
        ChunkManager chunkManager;

        // 生成附近的Chunk
        const int renderDistance = 2;
        for (int z = -renderDistance; z <= renderDistance; z++) {
            for (int x = -renderDistance; x <= renderDistance; x++) {
                chunkManager.getChunk(x, z);
            }
        }

        // 创建Buffer对象
        Buffer buffer;

        // 相机控制设置
        float cameraSpeed = 10.0f;
        float mouseSensitivity = 0.1f;
        bool mouseLocked = false;
        Input::setMouseLocked(mouseLocked);

        // 主循环
        while (!window.shouldClose()) {
            // 更新时间和输入
            Time::update();
            Input::update();

            // 处理输入
            if (Input::isKeyPressed(GLFW_KEY_ESCAPE)) {
                window.close();
            }

            // 切换鼠标锁定状态
            if (Input::isKeyDown(GLFW_KEY_TAB)) {
                mouseLocked = !mouseLocked;
                Input::setMouseLocked(mouseLocked);
            }

            // 获取delta时间
            float deltaTime = static_cast<float>(Time::getDeltaTime());

            // 相机移动
            glm::vec3 moveDelta(0.0f);
            if (Input::isKeyPressed(GLFW_KEY_W)) {
                moveDelta += camera.getFront() * cameraSpeed * deltaTime;
            }
            if (Input::isKeyPressed(GLFW_KEY_S)) {
                moveDelta -= camera.getFront() * cameraSpeed * deltaTime;
            }
            if (Input::isKeyPressed(GLFW_KEY_A)) {
                moveDelta -= camera.getRight() * cameraSpeed * deltaTime;
            }
            if (Input::isKeyPressed(GLFW_KEY_D)) {
                moveDelta += camera.getRight() * cameraSpeed * deltaTime;
            }
            if (Input::isKeyPressed(GLFW_KEY_SPACE)) {
                moveDelta += camera.getUp() * cameraSpeed * deltaTime;
            }
            if (Input::isKeyPressed(GLFW_KEY_LEFT_SHIFT)) {
                moveDelta -= camera.getUp() * cameraSpeed * deltaTime;
            }
            camera.move(moveDelta);

            // 相机旋转（鼠标控制）
            if (mouseLocked) {
                double mouseDeltaX, mouseDeltaY;
                Input::getMouseDelta(mouseDeltaX, mouseDeltaY);
                camera.rotate(static_cast<float>(mouseDeltaX) * mouseSensitivity, 
                             -static_cast<float>(mouseDeltaY) * mouseSensitivity);
            }

            // 清空屏幕
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            // 使用着色器
            shader.use();
            shader.setMat4("uViewProjection", camera.getViewProjectionMatrix());

            // 绑定纹理
            textureAtlas.bind(0);
            shader.setInt("uTextureAtlas", 0);
            
            // Draw all chunks
            const auto& chunks = chunkManager.getChunks();
            for (auto it = chunks.begin(); it != chunks.end(); ++it) {
                const auto& chunk = it->second;
                // Generate mesh for the chunk
                Mesh mesh = chunkManager.generateChunkMesh(*chunk);
                
                // Skip empty meshes
                if (mesh.isEmpty()) {
                    continue;
                }
                
                // Set up VBO
                buffer.createVBO(mesh.getVertices().data(), mesh.getVertexCount() * sizeof(cppcraft::Vertex), Buffer::UsageType::STREAM_DRAW);
                
                // Set position attribute
                buffer.bindVAO();
                buffer.bindVBO();
                glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(cppcraft::Vertex), reinterpret_cast<const void*>(offsetof(cppcraft::Vertex, position)));
                glEnableVertexAttribArray(0);
                
                // Set texture coordinate attribute
                glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(cppcraft::Vertex), reinterpret_cast<const void*>(offsetof(cppcraft::Vertex, texCoord)));
                glEnableVertexAttribArray(1);
                buffer.unbindVBO();
                
                // Set up IBO
                buffer.createIBO(mesh.getIndices().data(), mesh.getIndexCount() * sizeof(uint32_t), Buffer::UsageType::STREAM_DRAW);
                
                // Draw
                buffer.bindVAO();
                glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(mesh.getIndexCount()), GL_UNSIGNED_INT, nullptr);
                buffer.unbindVAO();
            }
            
            // 解绑纹理
            textureAtlas.unbind(0);

            // 交换缓冲区
            window.swapBuffers();
            window.update();
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}

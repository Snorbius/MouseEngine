#pragma once

// ReSharper disable once CppUnusedIncludeDirective
#include <functional>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/vec2.hpp>

#include "LogManager.h"
#include "SceneRecorder.h"
#include "ImGuiWindows/EngineUI.h"
#include "RecordedFrame.h"
#include "Temporary/HotReloadContainer.h"

class BaseSystem;
class EntityManager;
class ComponentManager;
class FlyingPlayer;
class Scene;
class FlyingPlayerWithCamera;
class BaseCamera;
class BaseRenderer;
class AssetManager;
class InputManager;
class TimeManager;
class SceneRecorder;

class IKeyboardInputCallback;
using namespace MouseLogs;

#define DEFAULT_WINDOW_WIDTH 800
#define DEFAULT_WINDOW_HEIGHT 600
#define DEFAULT_WINDOW_NAME "Mouse Engine"

class MouseEngineContext
{
public:
    MouseEngineContext(MouseEngineContext& context) = delete;
    void operator=(const MouseEngineContext&) = delete;
    
    /** Fetch the engine context instance */
    static MouseEngineContext* GetInstance();
    std::vector<IKeyboardInputCallback*> inputObjects;
    
    glm::ivec2 framebufferSize = glm::ivec2(DEFAULT_WINDOW_WIDTH, DEFAULT_WINDOW_HEIGHT);
    
    int numPlayers = 1;
    
private:
    HotReloadContainer hrc;
    
    GLFWwindow* contextWindow = nullptr;
    bool wireframe = false;
    
    std::vector<BaseSystem*> processSystems;
    
    std::vector<RecordedFrame> currentPlayback;
    
    bool InitialiseGLFW();
    bool InitialiseGLAD();
    bool InitialiseDebugContext();
    void ToggleWireframe();
    void InitialiseImGui();
    
    void HandleProcess();
    void RenderImGui(EngineUI* engineUI);

protected:
    static inline MouseEngineContext* engineContextInstance;
    static void StaticInputCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    void InputCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void StaticResizeCallback(GLFWwindow* window, int width, int height);
    void ResizeCallback(GLFWwindow* window, int width, int height);
    
    MouseEngineContext();
    ~MouseEngineContext();
    
public:
    // TODO: Why pointers?
    TimeManager* Time;
    InputManager* Input;
    AssetManager* Assets;
    BaseRenderer* Renderer;
    ComponentManager* Components;
    EntityManager* Entities;
    SceneRecorder* Recorder;
    
    Scene* ActiveScene = nullptr;
    
    /** Starts the full engine loop */
    void EngineLoop();

    /**
     * Register a system to receive process call every engine tick. BaseSystem does this by default.
     * @param system The system to register
     */
    void RegisterForProcess(BaseSystem* system);
    
    /**
     * Returns whether the application has focus or not.
     * @return Whether it has focus
     */
    bool HasFocus() const;

    /**
     * Loads a scene and makes it the currently active one. This will also delete/unload the previous active scene.
     * @param scenePath The path to the scene.
     */
    void LoadScene(const std::string& scenePath);
    
    void StartRecordedPlayback(std::string path);
};

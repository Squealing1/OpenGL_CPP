#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <shader_s.h>
#include <stb_image.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <camera.h>
#include <sys/types.h>
// Function Prototypes
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
Camera ourCamera(-1.94475f,-0.665102f,4.51789f,0.0f,1.0f,0.0f,-48.1011f,13.3001f);
// Global Variables
float pitch = 0.0f;
float deltaTime = 0.0f;	// Time between current frame and last frame
float lastFrame = 0.0f; // Time of last frame
float lastX = 400, lastY = 300;
glm::vec3 initLightPos(0, 0, 2.0f);
glm::vec3 lightPos = initLightPos;

float mxoffset = 0.0f;
float myoffset = 0.0f;
void update_deltatime();
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
bool firstMouse = true;


struct Scene{
    glm::mat4 view;
    glm::mat4 projection;
};

struct Material{
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float shininess;
};

struct Light{
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
};

void renderCube(GLFWwindow* window,Scene scene,  Shader shader, unsigned int VAO, Material matty, Light light);
void render(GLFWwindow* window,Scene scene, float fov, Shader lightingShader, Shader lightSourceShader,unsigned int lightVAO, unsigned int objectVAO);




int main()
{
    // Initization
    // Initialize glfw
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create glfw window
    //For Mac OS X uncomment the line below.
    //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    GLFWwindow* window = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // Start GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Set viewport
    glViewport(0, 0, 800, 600);

    unsigned int vertex_count = 6;



    float vertices[] = {
        //  points              normal vectors
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
        0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,

        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

        0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
        0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
        0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
        0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
        0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
        0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
        0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
        0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
        0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
        0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
    };





    Shader lightingShader("shaders/3.3.shader.vs", "shaders/3.3.shader.fs");
    Shader lightSourceShader("shaders/3.3.shader.vs", "shaders/light-source.fs");



    unsigned int VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Object Cube -------------------------------------------------
    unsigned int objectVAO;
    glGenVertexArrays(1, &objectVAO);
    glBindVertexArray(objectVAO);
    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, vertex_count * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, vertex_count * sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    lightingShader.use();
    lightingShader.setVec3("objectColor", glm::vec3(1.0f, 0.5f, 0.31f));
    lightingShader.setVec3("lightColor",   glm::vec3(1.0f, 1.0f, 1.0f));
    lightingShader.use();
    glm::mat4 objectModel = glm::mat4(1.0f);
    lightingShader.setMat4("model",objectModel);



    // Light Source -------------------------------------------------
    unsigned int lightVAO;
    glGenVertexArrays(1, &lightVAO);
    glBindVertexArray(lightVAO);
    // we only need to bind to the VBO, the container's VBO's data already contains the data.
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    // set the vertex attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, vertex_count * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    lightSourceShader.use();
    lightSourceShader.setVec3("objectColor", glm::vec3(1.0f, 0.5f, 0.31f));
    lightSourceShader.setVec3("lightColor",   glm::vec3(1.0f, 1.0f, 1.0f));
    glm::mat4 lightModel = glm::mat4(1.0f);
    lightModel = glm::translate(lightModel, lightPos);
    lightModel = glm::scale(lightModel, glm::vec3(0.2f));
    lightSourceShader.setMat4("model",lightModel);






    glm::mat4 projection;
    float fov = 45.0f;
    glm::mat4 view = glm::mat4(1.0f);
    float frameStartTime = static_cast<float>(glfwGetTime());
    float globalStartTime = static_cast<float>(glfwGetTime());
    float FPS = 60;
    float lightMoveDistance = 1.0f;
    float move_freq = 3.0f;
    u_int32_t frames = 0.0f;
    // Rendering loop
    glEnable(GL_DEPTH_TEST);
    while(!glfwWindowShouldClose(window))
    {
        float globalCurrentTime = static_cast<float>(glfwGetTime());
        float globalTimePassed = globalCurrentTime - globalStartTime;
        float frameTimePassed = globalCurrentTime - frameStartTime;
        // Input
        update_deltatime();
        processInput(window);
        // Rendering


        // Matrix Transformation
        view = ourCamera.GetViewMatrix();
        fov = ourCamera.Zoom;
        projection = glm::perspective(glm::radians(fov), 800.0f / 600.0f, 0.1f, 100.0f);
        Scene scene;
        scene.view = view;
        scene.projection = projection;
        // Prevents stuttering by rendering at the refresh rate
        if(frameTimePassed >= 1/FPS){
            frames+=1;
            //std::cout << "Global Time passed: " << globalTimePassed << std::endl;
            float constantTime = 2.3f;
            lightPos.x = initLightPos.x + lightMoveDistance*cos(move_freq*constantTime);
            lightPos.y = initLightPos.y + lightMoveDistance*sin(move_freq*constantTime);

        lightModel = glm::mat4(1.0f);
        lightModel = glm::translate(lightModel, lightPos);
        lightModel = glm::scale(lightModel, glm::vec3(0.2f));
        lightSourceShader.setMat4("model", lightModel);
        render(window,scene,fov,lightingShader,lightSourceShader,lightVAO,objectVAO);
        frameStartTime=static_cast<float>(glfwGetTime());
        if( frames % 60 == 0 ){
            std::cout << "Frames: " << frames << std::endl;
            std::cout << "Camera: " << ourCamera << std::endl;

            }
        }

        // This is not part of rendering
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void render(GLFWwindow* window,Scene scene, float fov, Shader lightingShader, Shader lightSourceShader,unsigned int lightVAO, unsigned int objectVAO)	{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // Set window background color
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    Material matty = {
        glm::vec3(1.0f, 0.5f, 0.31f),
        glm::vec3(1.0f, 0.5f, 0.31f),
        glm::vec3(0.5f, 0.5f, 0.5f),
        32.0f};
    Light light = {glm::vec3(  0.2f, 0.2f, 0.2f),
    glm::vec3(  0.5f, 0.5f, 0.5f), // darken diffuse light a bit
    glm::vec3( 1.0f, 1.0f, 1.0f)};
    renderCube(window,scene,lightingShader,objectVAO,matty,light);
    renderCube(window,scene,lightSourceShader,lightVAO, matty,light);

    // Check and call events and swap the buffers
    glfwSwapBuffers(window);
}


void renderCube(GLFWwindow* window,Scene scene,  Shader shader, unsigned int VAO, Material matty, Light light){
    glBindVertexArray(VAO);
    shader.use();
    glm::vec3 lightColor;
    lightColor.x = sin(glfwGetTime() * 2.0f);
    lightColor.y = sin(glfwGetTime() * 0.7f);
    lightColor.z = sin(glfwGetTime() * 1.3f);
      
    glm::vec3 diffuseColor = lightColor   * glm::vec3(0.5f); 
    glm::vec3 ambientColor = diffuseColor * glm::vec3(0.2f);
    shader.setMat4("view",scene.view);
    shader.setMat4("projection",scene.projection);
    shader.setVec3("lightPos", lightPos);
    shader.setVec3("viewPos", ourCamera.Position);
    shader.setVec3("material.ambient", matty.ambient);
    shader.setVec3("material.diffuse", matty.diffuse);
    shader.setVec3("material.specular", matty.specular);
    shader.setFloat("material.shininess", matty.shininess);
    shader.setVec3("light.ambient", light.ambient * lightColor);
    shader.setVec3("light.diffuse", light.diffuse * light.ambient);
    shader.setVec3("light.specular", light.specular);
    shader.setVec3("lightColor", lightColor);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

bool key_press(GLFWwindow *window, int key){
    return glfwGetKey(window, key) == GLFW_PRESS;
}

void reset_mouse_offset(){
    mxoffset = 0.0f;
    myoffset = 0.0f;
}

void processInput(GLFWwindow *window)
{

    if(key_press(window, GLFW_KEY_ESCAPE) || key_press(window, GLFW_KEY_ENTER) || (key_press(window, GLFW_KEY_CAPS_LOCK) && key_press(window,GLFW_KEY_LEFT_BRACKET)))
        glfwSetWindowShouldClose(window, true);
    if (key_press(window, GLFW_KEY_W)) ourCamera.ProcessKeyboard(Camera_Movement::FORWARD,deltaTime);
    if (key_press(window, GLFW_KEY_A)) ourCamera.ProcessKeyboard(Camera_Movement::LEFT,deltaTime);
    if (key_press(window, GLFW_KEY_S)) ourCamera.ProcessKeyboard(Camera_Movement::BACKWARD,deltaTime);
    if (key_press(window, GLFW_KEY_D)) ourCamera.ProcessKeyboard(Camera_Movement::RIGHT,deltaTime);
    if (key_press(window, GLFW_KEY_SPACE)) ourCamera.ProcessKeyboard(Camera_Movement::UP,deltaTime);
    if (key_press(window, GLFW_KEY_LEFT_SHIFT)) ourCamera.ProcessKeyboard(Camera_Movement::DOWN,deltaTime);


}

void update_deltatime(){
    float currentFrame = static_cast<float>(glfwGetTime());
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;
}




void mouse_callback(GLFWwindow* window, double xpos, double ypos){

    if (firstMouse){
        mxoffset=0;
        myoffset=0;
        firstMouse = false;
    }
    else{
        mxoffset += xpos - lastX;
        myoffset += lastY - ypos; // reversed since y-coordinates range from bottom to top
    }


    lastX = xpos;
    lastY = ypos;
    ourCamera.ProcessMouseMovement(mxoffset, myoffset);
    reset_mouse_offset();


}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    ourCamera.ProcessMouseScroll(yoffset);
}

#include <glad/glad.h>   // OpenGL 函数加载器
#include <GLFW/glfw3.h>  // GLFW：窗口、输入、OpenGL Context

int main() {
    // 初始化 GLFW
    // GLFW 是一个窗口库：
    //   - 创建窗口
    //   - 处理键盘鼠标
    //   - 创建 OpenGL Context
    // 不调用 glfwInit()，后面 GLFW API 都不能用
    glfwInit();

    // 指定 OpenGL 主版本号 = 3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    // 指定 OpenGL 次版本号 = 3
    // OpenGL 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    // 指定使用 Core Profile
    // Core: 现代 OpenGL
    // Compatibility: 兼容旧版 OpenGL
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 创建窗口
    // 800, 600: 窗口宽高
    // "OpenGL": 窗口标题
    // nullptr: 不使用全屏显示器
    // nullptr: 不共享其他窗口的 OpenGL Context
    GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL", nullptr, nullptr);

    // 创建失败
    // 常见原因：
    //   - OpenGL版本不支持
    //   - GLFW初始化失败
    //   - 显卡驱动问题
    if (!window) return -1;

    // 将当前窗口的 OpenGL Context 设置为当前线程使用
    // 后面所有 glXXX 调用：
    //   glClear
    //   glViewport
    //   glDrawArrays
    // 都会作用于这个 Context
    glfwMakeContextCurrent(window);

    // 初始化 GLAD
    // OpenGL 函数不是直接可用的，
    // 必须运行时从显卡驱动获取函数地址
    //
    // glfwGetProcAddress: GLFW 提供的“获取 OpenGL函数地址”的函数
    // gladLoadGLLoader: GLAD 自动加载所有 OpenGL 函数指针
    //
    // 如果失败 glClear / glCreateShader 等函数都会是 NULL
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    // 设置 OpenGL 视口（viewport）
    // 左下角x = 0
    // 左下角y = 0
    // 宽 = 800
    // 高 = 600
    //
    // 含义：OpenGL 渲染结果映射到窗口哪个区域
    glViewport(0, 0, 800, 600);

    // 主循环
    // 只要窗口没被关闭，就一直渲染
    while (!glfwWindowShouldClose(window)) {
        // 检测 ESC 键是否按下
        // GLFW_PRESS: 当前帧按下
        if (glfwGetKey(window, GLFW_KEY_ESCAPE)) glfwSetWindowShouldClose(window, true);

        // 设置清屏颜色
        // 参数：R G B A
        // 范围：0.0 ~ 1.0
        glClearColor(0.1f, 0.2f, 0.3f, 1.0f);

        // 清空颜色缓冲区
        // 可以理解成用上面的颜色填满整个窗口
        // GL_COLOR_BUFFER_BIT: 表示清空颜色缓冲
        glClear(GL_COLOR_BUFFER_BIT);

        // 交换前后缓冲区
        // OpenGL 默认双缓冲：
        // front buffer: 正在显示
        // back buffer: 正在绘制
        // 绘制完成后交换：back -> front
        // 这样避免画面闪烁
        glfwSwapBuffers(window);

        // 处理窗口事件
        // 包括：
        //   - 键盘
        //   - 鼠标
        //   - 窗口移动
        //   - 窗口关闭
        //
        // 不调用的话窗口会“假死”
        glfwPollEvents();
    }

    // 清理 GLFW 资源
    glfwTerminate();
}

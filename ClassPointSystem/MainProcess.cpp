#if defined(UNICODE) && !defined(_UNICODE)
    #define _UNICODE
#elif defined(_UNICODE) && !defined(UNICODE)
    #define UNICODE
#endif

#include <tchar.h>
#include <windows.h>
#include"./BasicClass.h"

/*  声明窗口过程函数  */
LRESULT CALLBACK WindowProcedure (HWND, UINT, WPARAM, LPARAM);

LogOutput lgop;

/*  将类名定义为全局变量  */
TCHAR szClassName[ ] = _T("CodeBlocksWindowsApp");

int WINAPI WinMain (HINSTANCE hThisInstance,
                     HINSTANCE hPrevInstance,
                     LPSTR lpszArgument,
                     int nCmdShow)
{
    HWND hwnd;               /* 这是我们窗口的句柄 */
    MSG messages;            /* 这里保存发送给应用程序的消息 */
    WNDCLASSEX wincl;        /* 窗口类结构体数据 */

    /* 窗口结构体 */
    wincl.hInstance = hThisInstance;
    wincl.lpszClassName = szClassName;
    wincl.lpfnWndProc = WindowProcedure;      /* 该函数由 Windows 调用 */
    wincl.style = CS_DBLCLKS;                 /* 捕获双击事件 */
    wincl.cbSize = sizeof (WNDCLASSEX);

    /* 使用默认图标和鼠标指针 */
    wincl.hIcon = LoadIcon (NULL, IDI_APPLICATION);
    wincl.hIconSm = LoadIcon (NULL, IDI_APPLICATION);
    wincl.hCursor = LoadCursor (NULL, IDC_ARROW);
    wincl.lpszMenuName = NULL;                 /* 无菜单 */
    wincl.cbClsExtra = 0;                      /* 窗口类结构体之后无额外字节 */
    wincl.cbWndExtra = 0;                      /* 窗口实例之后无额外字节 */
    /* 使用 Windows 默认颜色作为窗口背景色 */
    wincl.hbrBackground = (HBRUSH) COLOR_BACKGROUND;

    /* 注册窗口类，如果失败则退出程序 */
    if (!RegisterClassEx (&wincl))
        return 0;

    /* 窗口类已注册，现在创建程序窗口 */
    hwnd = CreateWindowEx (
           0,                   /* 扩展样式，用于更多变化 */
           szClassName,         /* 类名 */
           _T("Code::Blocks Template Windows App"),       /* 标题文本 */
           WS_OVERLAPPEDWINDOW, /* 默认窗口样式 */
           CW_USEDEFAULT,       /* Windows 决定位置 */
           CW_USEDEFAULT,       /* 窗口在屏幕上的最终位置 */
           544,                 /* 程序窗口宽度 */
           375,                 /* 以及高度（以像素为单位） */
           HWND_DESKTOP,        /* 该窗口是桌面的子窗口 */
           NULL,                /* 无菜单 */
           hThisInstance,       /* 程序实例句柄 */
           NULL                 /* 无窗口创建数据 */
           );

    /* 在屏幕上显示窗口 */
    ShowWindow (hwnd, nCmdShow);

    /* 运行消息循环。它将一直运行，直到 GetMessage() 返回 0 */
    while (GetMessage (&messages, NULL, 0, 0))
    {
        /* 将虚拟键消息转换为字符消息 */
        TranslateMessage(&messages);
        /* 将消息发送给窗口过程函数 */
        DispatchMessage(&messages);
    }
    lgop.ProcessStop();

    /* 程序的返回值是 0 —— 即 PostQuitMessage() 传入的值 */
    return messages.wParam;
}


/*  该函数由 Windows 的 DispatchMessage() 函数调用  */

LRESULT CALLBACK WindowProcedure (HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)                  /* 处理消息 */
    {
        case WM_DESTROY:
            PostQuitMessage (0);       /* 向消息队列发送 WM_QUIT 消息 */
            break;
        default:                      /* 对于我们不处理的消息 */
            return DefWindowProc (hwnd, message, wParam, lParam);
    }

    return 0;
}




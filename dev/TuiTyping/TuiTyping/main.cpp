#include <iostream>
#include "RenderServer.h"
#include "ConsoleMode.h"
#include "FrameTimeLimit.h"
#include "InputBuffer.h"
#include "TestRunner.h"
#include "TimedTestRunner.h"

int main()
{
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    ConsoleModeGuard* g_pGuard = new ConsoleModeGuard(hIn, hOut);

    std::cout << SHOW_ALTERNATE_BUFFER(true);

    InputBuffer* g_pInputBuffer = new InputBuffer(hIn);
    TestRunner* g_pTestRunner = new TimedTestRunner();

    FrameTimeLimit* g_pFrameTimeLimiter = new FrameTimeLimit(std::chrono::milliseconds(10));
    RenderServer* g_pRenderServer = new RenderServer(hOut, g_pTestRunner);

    g_pTestRunner->m_testWords = { "this", "is", "my", "example", "test", "that", "showcases", "the", "functionality", "of", "the", "render", "server" };

    bool exit = false;
    while (!exit) {
        g_pInputBuffer->poll(0); // check for new inputs
        while (!g_pInputBuffer->empty()) {
            std::optional<InputEvent> ev = g_pInputBuffer->pop();
            if (!ev) {
                continue; //break?
            }

            if (ev->type == EventType::Resize) {
                continue; // TODO: implement this
            }
            if (ev->type == EventType::Key) {
                KeyEvent k = ev->key;
                
                if (!k.keyDown) {
                    continue;
                }

                if (k.vk == VK_SPACE) {
                    g_pTestRunner->m_typedWords.push_back(std::string());
                    continue;
                }

                if (k.vk == VK_BACK) {
                    if (g_pTestRunner->m_typedWords.empty()) {
                        continue;
                    }

                    if (g_pTestRunner->m_typedWords.back().empty() && g_pTestRunner->m_typedWords.size() > 1) {
                        g_pTestRunner->m_typedWords.pop_back();
                    }
                    else if (!g_pTestRunner->m_typedWords.back().empty()) {
                        g_pTestRunner->m_typedWords.back().pop_back();
                    }
                    
                    continue;
                }

                if ((k.ch >= L'a' && k.ch <= L'z') || (k.ch >= L'A' && k.ch <= L'Z')) { // TODO: shift this to VK checks for keymap support (stretch goal?)
                    if (g_pTestRunner->m_typedWords.empty()) { g_pTestRunner->m_typedWords.push_back(std::string()); }
                    g_pTestRunner->m_typedWords.back() += static_cast<char>(k.ch);
                    continue;
                }
            }
        }

        g_pRenderServer->writeScreen();
        g_pFrameTimeLimiter->waitNextFrame();
    }
    
    delete g_pInputBuffer;
    delete g_pFrameTimeLimiter;
    delete g_pGuard;
}
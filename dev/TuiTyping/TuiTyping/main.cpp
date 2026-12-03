#include <iostream>
#include "RenderServer.h"
#include "ConsoleMode.h"
#include "FrameTimeLimit.h"
#include "InputBuffer.h"
#include "TestRunner.h"
#include "TimedTestRunner.h"

#define VK_C 0x43

int main()
{
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    ConsoleModeGuard* g_pGuard = new ConsoleModeGuard(hIn, hOut);

    std::cout << SHOW_ALTERNATE_BUFFER(true);
    srand((unsigned int)time(nullptr));

    InputBuffer* g_pInputBuffer = new InputBuffer(hIn);
    TestRunner* g_pTestRunner = new TimedTestRunner();
    TestGenerator* g_pTestGenerator = new TestGenerator();

    FrameTimeLimit* g_pFrameTimeLimiter = new FrameTimeLimit(std::chrono::milliseconds(10));
    RenderServer* g_pRenderServer = new RenderServer(hOut, g_pTestRunner);

    //g_pTestRunner->m_testWords = { "this", "is", "my", "example", "test", "that", "showcases", "the", "functionality", "of", "the", "render", "server" };
    g_pTestRunner->newTest(5);

    bool exit = false;
    while (!exit) {
        g_pInputBuffer->poll(0); // check for new inputs
        while (!g_pInputBuffer->empty()) {
            std::optional<InputEvent> ev = g_pInputBuffer->pop();
            if (!ev) {
                continue; //break?
            }

            if (ev->type == EventType::Resize) {
                g_pRenderServer->resizeScreen(ev->resize.rows, ev->resize.cols);
                continue;
            }
            if (ev->type == EventType::Key) {
                KeyEvent k = ev->key;
                
                if (!k.keyDown) {
                    continue;
                }

                if (k.vk == VK_TAB) {
                    if (g_pTestRunner) {
                        g_pTestRunner->newTest(5);
                        g_pRenderServer->setDirtyScreen();
                    }
                    continue;
                }

                if (g_pTestRunner && g_pTestRunner->isTestOver()) {
                    continue;
                }

                if (k.vk == VK_SPACE) {
                    g_pTestRunner->m_typedWords.push_back(std::string());
                    continue;
                }

                if (k.vk == VK_BACK || k.vk == VK_DELETE) {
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

                if (k.vk == VK_C && k.controlState & LEFT_CTRL_PRESSED) {
                    exit = true;
                    break;
                }

                if ((k.ch >= L'a' && k.ch <= L'z') || (k.ch >= L'A' && k.ch <= L'Z')) { // TODO: shift this to VK checks for keymap support (stretch goal?)
                    if (g_pTestRunner->m_typedWords.empty()) { g_pTestRunner->m_typedWords.push_back(std::string()); }
                    g_pTestRunner->m_typedWords.back() += static_cast<char>(k.ch);
                    continue;
                }
            }
        }

        g_pTestRunner->testTick();
        g_pRenderServer->writeScreen();
        g_pFrameTimeLimiter->waitNextFrame();
    }
    
    delete g_pInputBuffer;
    delete g_pFrameTimeLimiter;
    delete g_pGuard;

    std::cout << ERASE_SCREEN() << SHOW_ALTERNATE_BUFFER(false) << SHOW_CURSOR(true);
}
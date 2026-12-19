#include <iostream>
#include "Global.h"
#include "RenderServer.h"
#include "ConsoleMode.h"
#include "FrameTimeLimit.h"
#include "InputBuffer.h"
#include "PopupManager.h"
#include "TestRunner.h"
#include "TimedTestRunner.h"
#include "WordTestRunner.h"
#include "ZenTestRunner.h"

#define VK_C 0x43

int main()
{
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    ConsoleModeGuard guard(hIn, hOut);

    std::cout << SHOW_ALTERNATE_BUFFER(true);
    srand((unsigned int)time(nullptr));

    AppContext ctx;
    std::cout << SET_CONSOLE_BG_RGB(ctx.settings.theme.consoleBg) << std::flush;
    auto createTestRunner = [](TestType type) -> TestRunner* {
        if (type == TestType::Words) {
            return new WordTestRunner();
        }
		if (type == TestType::Zen) {
			return new ZenTestRunner();
		}
        return new TimedTestRunner();
    };

    InputBuffer* g_pInputBuffer = new InputBuffer(hIn);
    TestRunner* g_pTestRunner = createTestRunner(ctx.settings.testType);
    PopupManager popupManager(ctx);

    FrameTimeLimit* g_pFrameTimeLimiter = new FrameTimeLimit(std::chrono::milliseconds(10));
    RenderServer* g_pRenderServer = new RenderServer(hOut, g_pTestRunner, &ctx.settings, &popupManager);
    popupManager.resizeScreen(g_pRenderServer->getRows(), g_pRenderServer->getCols());

    g_pTestRunner->newTest(ctx.settings.activeTestGoal());

    bool exit = false;
    while (!exit) {
        if (g_pTestRunner && !g_pTestRunner->isTestOver()) {
            g_pInputBuffer->poll(0); // check for new inputs
        }
        else {
            g_pInputBuffer->poll(100); // wait a bit for input while on end screen
        }
        
        while (!g_pInputBuffer->empty()) {
            std::optional<InputEvent> ev = g_pInputBuffer->pop();
            if (!ev) {
                continue; //break?
            }

            if (ev->type == EventType::Resize) {
                g_pRenderServer->resizeScreen(ev->resize.rows, ev->resize.cols);
                popupManager.resizeScreen(ev->resize.rows, ev->resize.cols);
                continue;
            }
            if (ev->type == EventType::Key) {
                KeyEvent k = ev->key;
                
                if (!k.keyDown) {
                    continue;
                }

                if (k.vk == VK_C && (k.controlState & LEFT_CTRL_PRESSED)) {
                    ctx.actions.exitProgram = true;
                    break;
                }

                if (k.vk == VK_ESCAPE) {
                    if (popupManager.isMenuActive()) {
                        popupManager.goBack();
                    }
                    else {
                        popupManager.open();
                    }
                    continue;
                }

                if (popupManager.isMenuActive()) {
                    popupManager.handleKey(k);
                    continue;
                }

                if (k.vk == VK_TAB) {
                    ctx.actions.restartTest = true;
                    continue;
                }

                if (g_pTestRunner && g_pTestRunner->isTestOver()) {
                    continue;
                }

                if (k.vk == VK_SPACE) {
                    if (g_pTestRunner->m_typedWords.empty() || g_pTestRunner->m_typedWords.back().empty()) {
                        continue;
                    }
                    else {
                        g_pTestRunner->m_typedWords.push_back(std::string());
                        continue;
                    }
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

                //if ((k.ch >= L'a' && k.ch <= L'z') || (k.ch >= L'?' && k.ch <= L'Z') || (k.ch >= L'0' && k.ch <= L';') || ()) { // TODO: shift this to VK checks for keymap support (stretch goal?)
                // a-z, A-Z, !@&%${}|()"'1234567890-=+_`~/?.>,<[]\ (probably not exhaustive)
                if ((k.ch >= L'!' && k.ch <= L'~')) { // this covers all keys that we would really care for... and then some. none of the included chars are a problem.
                    if (g_pTestRunner->m_typedWords.empty()) { g_pTestRunner->m_typedWords.push_back(std::string()); }
                    g_pTestRunner->m_typedWords.back() += static_cast<char>(k.ch);
                    continue;
                }
            }
        }

        if (ctx.actions.exitProgram) {
            exit = true;
            ctx.actions = {};
            break;
        }
        if (ctx.actions.switchTestType) {
            delete g_pTestRunner;
            g_pTestRunner = createTestRunner(ctx.settings.testType);
            g_pTestRunner->newTest(ctx.settings.activeTestGoal());
            if (g_pRenderServer) {
                g_pRenderServer->setTestRunner(g_pTestRunner);
                g_pRenderServer->applySettings();
            }
        }
        else if (ctx.actions.restartTest) {
            if (g_pTestRunner) {
                g_pTestRunner->newTest(ctx.settings.activeTestGoal());
            }
            if (g_pRenderServer) {
                g_pRenderServer->applySettings();
            }
        }
        else if (ctx.actions.refreshScreen) {
            std::cout << SET_CONSOLE_BG_RGB(ctx.settings.theme.consoleBg) << std::flush;
            if (g_pRenderServer) {
                g_pRenderServer->applySettings();
            }
        }
        ctx.actions = {};

        g_pTestRunner->testTick();
        g_pRenderServer->writeScreen();
        g_pFrameTimeLimiter->waitNextFrame();
    }
    
    delete g_pRenderServer;
    delete g_pTestRunner;
    delete g_pInputBuffer;
    delete g_pFrameTimeLimiter;

    std::cout << RESET_CONSOLE_BG() << ERASE_SCREEN() << SHOW_ALTERNATE_BUFFER(false) << SHOW_CURSOR(true) << std::flush;
}
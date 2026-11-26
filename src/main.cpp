#include <Orka.hpp>

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    OrkaEngine::init("LastAssignment");
    OrkaEngine::intro();


    HardwareJudger::printToTerminal();

    while (Window::isOpen()) {
        float delta = Timing::getDelta("Main");
        OrkaEngine::update(delta);
    }

    OrkaEngine::deinit();
    return 0;
}

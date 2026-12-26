// TEngine 2027

#include "engine/engine.h"

int main() {
    BackEnd::Engine TEngine;
    TEngine.init();
    TEngine.run();
    TEngine.cleanup();

    return 0;
}

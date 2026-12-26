#ifndef INPUT_H
#define INPUT_H

#include <memory>

#include "window/window.h"

namespace Input {
	void init(BackEnd::Window* windowptr);
	void Update();
	void clearKeyStates();
	bool KeyPressed(unsigned int keyCode);
	bool KeyDown(unsigned int keyCode);
}


#endif // !INPUT_H
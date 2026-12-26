#ifndef TURBULENT_H
#define TURBULENT_H

#include "scene/scene.h"
#include "assetManager/assetManager.h"

namespace Scene
{

	class Turbulent : public SceneBase
	{
	public:
		explicit Turbulent(BackEnd::AssetManager& aM);
		void processInputs(const float dt) override;
		void update(const float dt) override;
	private:
		void initializeWorld();
		void initializeObjects();
		void initializePlayer();
	};

} // !namespace Scene

#endif // !TURBULENT_H

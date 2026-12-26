#ifndef PHYSICS_H
#define PHYSICS_H

#include "common.h"
#include "cTypes.h"

#include <vector>
#include <memory>
#include <cmath>
#include <cstdint>

namespace PHYS
{
	struct PhysicsObject
	{
		std::shared_ptr<Model> modelPtr;
		double position{};
		double acceleration{};
	};

	class SolverBase
	{
	public:
		virtual void SolverBase() = 0;
		virtual void update(float dt) = 0;
	private:

	protected:

	};

	template<typename T>
	inline VerletSolve(float dt, T object)
	{
		double prev_pos = T.position;
		float time = 0.0f;
		float vel = 0.0f;

		while (T.position > 0.0)
		{
			time += dt;
			T.position += vel * dt + 0.5 * T.acceleration * dt * dt;
			vel += T.acceleration * dt;
		}

		return velocity;
	}


}

#endif // !PHYSICS_H

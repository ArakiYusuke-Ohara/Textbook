#include "CameraBase.h"
#include <vector>

class Player;

class FramingCamera : public CameraBase
{
public:
	FramingCamera();
	virtual ~FramingCamera();

	void AddTarget(Player* target) { m_Targets.push_back(target); }

	void Step() override;
	void Update() override;
	void Draw() override;

private:
	std::vector<Player*>m_Targets;
};
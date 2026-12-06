#include"FanController.h"
#include<algorithm>
#include<cmath>

FanController::FanController()
	: currentAngle(110.0f), targetAngle(110.0f)
{
}

void FanController::Open()
{
	targetAngle = Fan::MaxOpening;
}

void FanController::Close()
{
	targetAngle = Fan::MinOpening;
}

void FanController::Increase(float step)
{
	targetAngle = std::min(Fan::MaxOpening, targetAngle + step);
}

void FanController::Decrease(float step)
{
	targetAngle = std::max(Fan::MinOpening, targetAngle - step);
}

void FanController::Update(float deltaTime)
{
	currentAngle += (targetAngle - currentAngle) * (1.0f - std::exp(-6.0f * deltaTime));
	if (std::fabs(targetAngle - currentAngle) < 0.01f)
	{
		currentAngle = targetAngle;
	}
}

float FanController::OpeningAngle() const
{
	return currentAngle;
}

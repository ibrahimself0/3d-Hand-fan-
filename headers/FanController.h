#ifndef FAN_CONTROLLER_CLASS_H
#define FAN_CONTROLLER_CLASS_H

#include"Fan.h"

class FanController
{
public:
	FanController();

	void Open();
	void Close();
	void Increase(float step);
	void Decrease(float step);
	void Update(float deltaTime);
	float OpeningAngle() const;

private:
	float currentAngle;
	float targetAngle;
};

#endif

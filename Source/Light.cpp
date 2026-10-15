#include "Light.h"

Light::Light()
{
}

Light::~Light()
{
}

void Light::Update()
{
	/*for (int i = 0; i < 3; i++) {
		handle[i] = CreateDirLightHandle(VECTOR3(1.0f, -1.0f, 0.0f));

		handle[i]
	}*/

	
	

	SetLightAmbColor(GetColorF(0.8, 0.8, 0.8, 0.0));

	//ChangeLightTypeDir(VECTOR3(0.0f, 0.0f, 0.0f));
	SetLightDirection(VECTOR3(1.0f, -1.0f, 0.0f));

	SetLightDifColor(GetColorF(1.0f, 0.5f, 0.3f, 0.0f));
	SetLightSpcColor(GetColorF(1.0f, 0.5f, 0.3f, 0.0f));

	//ChangeLightTypePoint(VECTOR3(-316.0f, 820.0f, 473.0f), 2000.0f, 0.0f, 0.0006f, 0.0f);
	//handle2 = ChangeLightTypePoint(VECTOR3(-316.0f, 820.0f, 473.0f), 2000.0f, 0.0f, 0.0006f, 0.0f);

	SetFogEnable(FALSE);
	SetFogColor(0, 0, 0);
	SetFogStartEnd(2.0f, 3000.0f);
	ObjectManager::SetShadowLight(VECTOR3(1, -1, 0));
	
}

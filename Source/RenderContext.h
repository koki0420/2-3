#pragma once

#include "Camera.h"
#include "RenderState.h"
#include "Light.h"

struct RenderContext
{
	ID3D11DeviceContext*	deviceContext;
	const RenderState*		renderState;
	const Camera*			camera;
	const LightManager*		lightManager = nullptr;

	DirectX::XMFLOAT4X4 viewProjection;

	//ハイライト用
	bool high_light = false;
	DirectX::XMFLOAT4 highlightColor =	{1,1,1,1};

	//リムライト用
	DirectX::XMFLOAT4 rimColor = {0,0,0,0};
	float rimEnabled = 0.0f;

	//UVスクロール用
	DirectX::XMFLOAT2 rimScroll = {0.0f,0.0f};
};

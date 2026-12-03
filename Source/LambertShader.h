#pragma once

#include "Shader.h"

class LambertShader : public Shader
{
public:
	LambertShader(ID3D11Device* device);
	~LambertShader() override = default;

	// 開始処理
	void Begin(const RenderContext& rc) override;

	// 更新処理
	void Update(const RenderContext& rc, const ModelResource::Material& material) override;

	// 終了処理
	void End(const RenderContext& rc) override;



private:
	struct CbMaterial
	{
		DirectX::XMFLOAT4 materialColor;
		DirectX::XMFLOAT4 highlightColor;

		float highlight;
		float rimEnabled;
		float rimPower;
		float rimIntensity;

		DirectX::XMFLOAT4 rimColor;

		DirectX::XMFLOAT2 rimScroll;
		DirectX::XMFLOAT2 padding;
	};

	Microsoft::WRL::ComPtr<ID3D11VertexShader>		vertexShader;
	Microsoft::WRL::ComPtr<ID3D11PixelShader>		pixelShader;
	Microsoft::WRL::ComPtr<ID3D11InputLayout>		inputLayout;
	Microsoft::WRL::ComPtr<ID3D11Buffer>			constantBuffer;

	//リムライトテクスチャ用
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> rimTexture;

	
};

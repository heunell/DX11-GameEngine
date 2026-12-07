#pragma once
#include "../Core/GameInfo.h"
#include "wrl.h"

class Shader
{
public:
	Shader()  = default;
	~Shader() = default;
	Shader(const Shader&)              = delete;
	Shader(Shader&&)	               = delete;
	Shader& operator = (const Shader&) = delete;
	Shader& operator = (Shader&&)	   = delete;

private:
	Microsoft::WRL::ComPtr<ID3D11VertexShader> _vertexShader = nullptr;
	Microsoft::WRL::ComPtr<ID3D11PixelShader>  _pixelShader  = nullptr;
	Microsoft::WRL::ComPtr<ID3D11InputLayout>  _inputLayout  = nullptr;
	Microsoft::WRL::ComPtr<ID3DBlob>           _vsBlob		 = nullptr;
	std::vector<D3D11_INPUT_ELEMENT_DESC>      _inputDescs;
	unsigned int                               _inputSize	 = 0;

	static bool Compile(const wchar_t* fileName, const char* entryName, const char* target, ID3DBlob** blob);

public:
	bool LoadVertexShader(ID3D11Device* device, const char* entryName, const wchar_t* fileName);
	bool LoadPixelShader (ID3D11Device* device, const char* entryName, const wchar_t* fileName);
	bool CreateInputLayout(ID3D11Device* device);
	void AddInputDesc(const char* semanticName, unsigned int semanticIndex, DXGI_FORMAT format, unsigned int size);
	void Bind(ID3D11DeviceContext* context);
};
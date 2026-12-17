#include "Shader.h"
#include "../Core/Log.h"

bool Shader::Compile(const wchar_t* fileName, const char* entryName, const char* target, ID3DBlob** blob)
{
	unsigned int compileFlag = 0;
#ifdef _DEBUG
	compileFlag = D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

	Microsoft::WRL::ComPtr<ID3DBlob> errorBlob = nullptr;
	if (FAILED(D3DCompileFromFile(fileName, nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, entryName, target, compileFlag, 0, blob, errorBlob.GetAddressOf())))
	{
		//if (errorBlob)
		//	OutputDebugStringA((char*)errorBlob->GetBufferPointer());
		if (errorBlob)
			Log::Error((char*)errorBlob->GetBufferPointer());
		return false;
	}
	return true;
}

bool Shader::LoadVertexShader(ID3D11Device* device, const char* entryName, const wchar_t* fileName)
{
	if (!Compile(fileName, entryName, "vs_5_0", _vsBlob.GetAddressOf()))
		return false;
	if(FAILED(device->CreateVertexShader(_vsBlob->GetBufferPointer(), _vsBlob->GetBufferSize(), nullptr, _vertexShader.GetAddressOf())))
		return false;
	return true;
}

bool Shader::LoadPixelShader(ID3D11Device* device, const char* entryName, const wchar_t* fileName)
{
	Microsoft::WRL::ComPtr<ID3DBlob> psBlob = nullptr;
	if (!Compile(fileName, entryName, "ps_5_0", psBlob.GetAddressOf()))
		return false;
	if(FAILED(device->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, _pixelShader.GetAddressOf())))
		return false;
	return true;
}

void Shader::AddInputDesc(const char* semanticName, unsigned int semanticIndex, DXGI_FORMAT format, unsigned int size)
{
	D3D11_INPUT_ELEMENT_DESC desc = {};
	desc.SemanticName			  = semanticName;   // 포인터만 저장하므로 문자열 리터럴을 넘겨야함 
	desc.SemanticIndex			  = semanticIndex;
	desc.Format					  = format;
	desc.InputSlot				  = 0;
	desc.AlignedByteOffset		  = _inputSize;		// 앞 요소들의 크기 합이 이 요소의 offset
	desc.InputSlotClass			  = D3D11_INPUT_PER_VERTEX_DATA;

	_inputSize += size;
	_inputDescs.push_back(desc);
}

bool Shader::CreateInputLayout(ID3D11Device* device)
{
	if (FAILED(device->CreateInputLayout(_inputDescs.data(), (unsigned int)_inputDescs.size(), _vsBlob->GetBufferPointer(), _vsBlob->GetBufferSize(), _inputLayout.GetAddressOf())))
		return false;
	_vsBlob.Reset(); // 레이아웃을 만들었으면 바이트코드는 더 필요없음
	return true;
}

void Shader::Bind(ID3D11DeviceContext* context)
{
	context->IASetInputLayout(_inputLayout.Get());
	context->VSSetShader(_vertexShader.Get(), nullptr, 0);
	context->PSSetShader(_pixelShader.Get(),  nullptr, 0);
}

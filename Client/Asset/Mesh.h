#pragma once
#include "../Core/GameInfo.h"
#include "wrl.h"

class Mesh
{
public:
	Mesh() = default;
	~Mesh() = default;
	Mesh(const Mesh&)			   = delete;
	Mesh(Mesh&&)				   = delete;
	Mesh& operator = (const Mesh&) = delete;
	Mesh& operator = (Mesh&&)	   = delete;
	
private:
	Microsoft::WRL::ComPtr<ID3D11Buffer> _vertexBuffer = nullptr;
	Microsoft::WRL::ComPtr<ID3D11Buffer> _indexBuffer  = nullptr;
	D3D11_PRIMITIVE_TOPOLOGY			 _topology	   = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

	unsigned int _stride     = 0;
	unsigned int _offset     = 0;
	unsigned int _indexCount = 0;

public:
	bool Initialize(ID3D11Device* device, const void* vertexData, unsigned int stride, unsigned int vertexCount, const std::vector<unsigned int>& indices, D3D11_PRIMITIVE_TOPOLOGY topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	void Render(ID3D11DeviceContext* context);
};


#include "Mesh.h"

//bool Mesh::Initialize(ID3D11Device* device, const std::vector<VertexColor>& vertices, const std::vector<unsigned int>& indices)
//{
//    _stride     = sizeof(VertexColor);
//    _offset     = 0;
//    _indexCount = (unsigned int)indices.size();
//
//    D3D11_BUFFER_DESC vertexBufferDesc      = {};
//    vertexBufferDesc.ByteWidth              = _stride * (unsigned int)vertices.size();
//    vertexBufferDesc.Usage                  = D3D11_USAGE_IMMUTABLE;
//    vertexBufferDesc.BindFlags              = D3D11_BIND_VERTEX_BUFFER;
//
//    D3D11_SUBRESOURCE_DATA vertexBufferData = {};
//    vertexBufferData.pSysMem                = vertices.data();
//
//    if (FAILED(device->CreateBuffer(&vertexBufferDesc, &vertexBufferData, _vertexBuffer.GetAddressOf())))
//        return false;
//
//    D3D11_BUFFER_DESC indexBufferDesc       = {};
//    indexBufferDesc.ByteWidth               = sizeof(unsigned int) * _indexCount;
//    indexBufferDesc.Usage                   = D3D11_USAGE_IMMUTABLE;
//    indexBufferDesc.BindFlags               = D3D11_BIND_INDEX_BUFFER;
//
//    D3D11_SUBRESOURCE_DATA indexBufferData  = {};
//    indexBufferData.pSysMem                 = indices.data();
//
//    if (FAILED(device->CreateBuffer(&indexBufferDesc, &indexBufferData, _indexBuffer.GetAddressOf())))
//        return false;
//
//    return true;
//}

bool Mesh::Initialize(ID3D11Device* device, const void* vertexData, unsigned int stride, unsigned int vertexCount, const std::vector<unsigned int>& indices)
{
    _stride = stride;
    _offset = 0;
    _indexCount = (unsigned int)indices.size();

    D3D11_BUFFER_DESC vertexBufferDesc      = {};
    vertexBufferDesc.ByteWidth              = _stride * vertexCount;
    vertexBufferDesc.Usage                  = D3D11_USAGE_IMMUTABLE;
    vertexBufferDesc.BindFlags              = D3D11_BIND_VERTEX_BUFFER;
    D3D11_SUBRESOURCE_DATA vertexBufferData = {};
    vertexBufferData.pSysMem                = vertexData;
    
    if (FAILED(device->CreateBuffer(&vertexBufferDesc, &vertexBufferData, _vertexBuffer.GetAddressOf())))
        return false;

    D3D11_BUFFER_DESC indexBufferDesc       = {};
    indexBufferDesc.ByteWidth               = sizeof(unsigned int) * _indexCount;
    indexBufferDesc.Usage                   = D3D11_USAGE_IMMUTABLE;
    indexBufferDesc.BindFlags               = D3D11_BIND_INDEX_BUFFER;

    D3D11_SUBRESOURCE_DATA indexBufferData  = {};
    indexBufferData.pSysMem                 = indices.data();

    if (FAILED(device->CreateBuffer(&indexBufferDesc, &indexBufferData, _indexBuffer.GetAddressOf())))
        return false;
        
    return true;
}

void Mesh::Render(ID3D11DeviceContext* context)
{
    context->IASetVertexBuffers(0, 1, _vertexBuffer.GetAddressOf(), &_stride, &_offset);
    context->IASetIndexBuffer(_indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    context->DrawIndexed(_indexCount, 0, 0);
}

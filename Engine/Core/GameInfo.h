#pragma once
// Master Header

#define DIRECTINPUT_VERSION 0x0800
#define SHADER_PATH  "ShaderPath"
#define TEXTURE_PATH "TexturePath"
#define TABLE_PATH   "TablePath"
#define SCENE_PATH   "ScenePath"

#include <Windows.h>
#include <stdio.h>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <map>
#include <list>
#include <vector>
#include <unordered_map>
#include <crtdbg.h>
#include <functional>
#include <string>
#include <stack>
#include <queue>
#include <process.h>
#include <math.h>
#include <algorithm>
#include <memory>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <dinput.h>
#include <dwrite.h>
#include <dwrite_3.h>
#include <d2d1.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dinput8.lib")
#pragma comment(lib, "dwrite.lib")
#pragma comment(lib, "d2d1.lib")

#include "Flag.h"
#include "DirectXTex.h"
#include "../Common/Vector2D.h"
#include "../Common/Vector3D.h"
#include "../Common/Vector4D.h"
#include "../Common/Matrix.h"

#ifdef _DEBUG
#pragma comment(lib, "DirectXTex_Debug.lib")
#else
#pragma comment(lib, "DirectXTex.lib")
#endif

struct VertexColor
{
	Vector3 Position;
	Vector4 Color;
	VertexColor() {}
	VertexColor(const Vector3& position, const Vector4& color) : Position(position), Color(color) {}
};

struct VertexUV
{
	Vector3 Position;
	Vector2 UV;
	VertexUV() {}
	VertexUV(const Vector3& position, const Vector2& uv) : Position(position), UV(uv) {}
};

struct TransformBufferData
{
	Matrix World;
	Matrix View;
	Matrix Projection;
};

struct AnimationFrameData
{
	Vector2 Start;
	Vector2 Size;
};

struct Animation2DBufferData
{
	Vector2 StartUV;
	Vector2 EndUV;
};

struct ColliderBufferData
{
	Vector4 Color;
};

struct Box2DInfo
{
	Vector2 Center;
	Vector2 Axis[2]; // 회전된 x, y 방향 (길이1)
	Vector2 Length;  // 반 길이 (중심 → 변)
};

struct CircleInfo
{
	Vector2 Center;
	float   Radius = 0.0f;
};

struct CollisionProfile
{
	std::string Name;
	unsigned int Channel	   = 0;			 // 이 프로필이 속한 채널 번호 (여러 프로필이 같은 채널 가능)
	unsigned int CollisionMask = 0xFFFFFFFF; // 비트 i = 채널 i 와 충돌하는지 (기본 : 모두 충돌)
};
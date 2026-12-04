#include "CameraEditor.h"
#include "../../../ImGui/imgui.h"
#include "../../Camera/Camera.h"
#include "../../Character/Mao/Mao.h"

CameraEditor::CameraEditor()
{
	camera = FindGameObject<Camera>();
	input = FindGameObject<InputManager>();
	mao = FindGameObject<Mao>();

	cameraCopyData.pos = camera->GetTransform().position;
	maoCopyData.pos = mao->GetTransform().position;
}

CameraEditor::~CameraEditor()
{
}

void CameraEditor::Update()
{
	CameraControl();

	camera->SetPosition(cameraCopyData.pos);
	camera->SetRotation(cameraCopyData.rot);

	mao->SetPosition(maoCopyData.pos);
}

void CameraEditor::Draw()
{
	ImGuiDraw();
}

void CameraEditor::ImGuiDraw()
{
	ImGui::Begin("CameraEditor");
	
	//カメラのポジションの表示や入力、スライダーでの入力も可能
	ImGui::DragFloat("CameraPositionX", &cameraCopyData.pos.x, 3.0f, -100000.0f, 100000.0f, "%.2f");
	ImGui::DragFloat("CameraPositionY", &cameraCopyData.pos.y, 3.0f, -100000.0f, 100000.0f, "%.2f");
	ImGui::DragFloat("CameraPositionZ", &cameraCopyData.pos.z, 3.0f, -100000.0f, 100000.0f, "%.2f");

	//カメラの角度の表示や入力、スライダーでの入力も可能
	ImGui::DragFloat("CameraRotionX", &cameraCopyData.rot.x, 0.005f, -180.0f, 180.0f, "%.2f");
	ImGui::DragFloat("CameraRotionY", &cameraCopyData.rot.y, 0.005f, -180.0f, 180.0f, "%.2f");

	//魔王君のポジションの表示や入力、スライダーでの入力も可能
	ImGui::DragFloat("MaoPositionX", &maoCopyData.pos.x, 3.0f, -100000.0f, 100000.0f, "%.2f");
	ImGui::DragFloat("MaoPositionZ", &maoCopyData.pos.z, 3.0f, -100000.0f, 100000.0f, "%.2f");

	ImGui::End();
}

void CameraEditor::CameraControl()
{
	auto rotation = camera->GetTransform().rotation;
	MATRIX rot = MGetRotXYZ(rotation);

	if (input->GetKeyPush().isLeftClick)
	{
		//MATRIX rot = MGetRotXYZ(rotation);

		// カメラ基準の右方向
		VECTOR3 right = VTransform(VECTOR3(1, 0, 0), rot);
		// カメラ基準の上方向
		VECTOR3 up = VTransform(VECTOR3(0, 1, 0), rot);

		// 左右移動
		cameraCopyData.pos -= right * input->GetKeyPush().sickRX * 10;

		// 上下移動
		cameraCopyData.pos += up * input->GetKeyPush().sickRY * 10;
	}
	else if (input->GetKeyPush().isRightClick)
	{
		cameraCopyData.rot.y += input->GetKeyPush().sickRX * 0.1f;
		cameraCopyData.rot.x += input->GetKeyPush().sickRY * 0.1f;
	}

	cameraCopyData.pos += VECTOR3(0, 0, 1) * input->GetKeyPush().wheel * rot * 20;

	// 最大回転角度（ラジアン）
	const float MaxRotationX = 1.4f; 
	//カメラのX軸の回転制限
	if(cameraCopyData.rot.x > MaxRotationX)
		cameraCopyData.rot.x = MaxRotationX;
	else if(cameraCopyData.rot.x < -MaxRotationX)
		cameraCopyData.rot.x = -MaxRotationX;
}
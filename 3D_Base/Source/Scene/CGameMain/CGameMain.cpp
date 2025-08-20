#include "CGameMain.h"
#include "Sound/CSoundManager.h"
#include "StaticMash/CStaticMeshManager.h"
#include "Collision/BoundingBox/BoundingBox.h"
#include "Collision/CBoundingSphere/CBoundingSphere.h"
#include <algorithm>
#include <cfloat>
#include <cmath>

// コンストラクタ.
CGameMain::CGameMain(CDirectX9* pDx9, CDirectX11* pDx11)
	: CSceneBase(pDx11)
	, m_pStcMeshObj(nullptr)
	, m_pStaticMeshGround(nullptr)
	, m_pSp3D(nullptr)
	, m_pSpriteGround(nullptr)
	, m_pSpriteExplosion(nullptr)
	, m_pStaticMeshRoboA(nullptr)
	, m_pStaticMeshRoboB(nullptr)
	, m_pStaticMeshBullet(nullptr)
	, m_pStaticMeshBSphere(nullptr)
	, m_pStaticMeshBBox(nullptr)
	, m_pStaticMeshWall(nullptr)

	, m_pGameMain(nullptr)
	, m_pSpriteTitle(nullptr)
	, m_pPlayer(nullptr)
	, m_pGround(nullptr)
	, m_pDbgText(nullptr)
	, m_pGameMainTime(nullptr)

	, m_debugLightPosition(0.f, 1.f, -1.f)
	, m_debugCameraPosition(0.0f, 5.0f, -5.0f)
	, m_debugCameraLook(0.0f, 2.0f, 5.0f)

	, m_useFirstPersonCamera(true)

	, m_IsBlockActive(false)
{
	m_pDx11 = pDx11;
	m_pDx9 = pDx9;

	CStaticMeshManager::GetInstance()->Create(*pDx9, *pDx11);

	m_Camera.vPosition = D3DXVECTOR3(0.0f, 5.0f, -5.0f);
	m_Camera.vLook = D3DXVECTOR3(0.0f, 2.0f, 5.0f);

	m_Light.vDirection = D3DXVECTOR3(0.f, 1.f, -1.f); //ライト方向.

	Initialize();
}

// デストラクタ.
CGameMain::~CGameMain()
{
	SAFE_DELETE(m_pGround);
	SAFE_DELETE(m_pPlayer);
	SAFE_DELETE(m_pStcMeshObj);


	SAFE_DELETE(m_pStaticMeshGround);
	SAFE_DELETE(m_pStaticMeshBullet);
	SAFE_DELETE(m_pStaticMeshBSphere);
	SAFE_DELETE(m_pStaticMeshBBox);
	SAFE_DELETE(m_pStaticMeshWall);
	SAFE_DELETE(m_pStaticMeshRoboA);
	SAFE_DELETE(m_pStaticMeshRoboB);

	SAFE_DELETE(m_pSp3D);
	SAFE_DELETE(m_pSpriteGround);
	SAFE_DELETE(m_pSpriteExplosion);
	SAFE_DELETE(m_pGameMain);
	SAFE_DELETE(m_pSpriteTitle);

	SAFE_DELETE(m_pDbgText);
	SAFE_DELETE(m_pGameMainTime);

	m_pDx11 = nullptr;
	m_pDx9 = nullptr;
}

void CGameMain::Initialize()
{
	m_Camera.vPosition = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	m_Camera.vLook = D3DXVECTOR3(0.0f, 0.0f, 1.0f);
}

void CGameMain::Create()
{
	m_pDbgText = new CDebugText();

	m_pStaticMeshGround = new CStaticMesh();
	m_pStaticMeshBullet = new CStaticMesh();
	m_pStaticMeshBSphere = new CStaticMesh();
	m_pStaticMeshBBox = new CStaticMesh();
	m_pStaticMeshWall = new CStaticMesh();

	m_pStcMeshObj = new CStaticMeshObject();

	m_pPlayer = new CPlayer();

	m_pGround = new CGround();

	m_pGameMainTime = new CGameMainTime();
	if (m_pGameMainTime)
	{
		m_pGameMainTime->SetTimeLimit(30.0f);
	}

	if (FAILED(m_pDbgText->Init(*m_pDx11)))
	{
		return;
	}

	m_pStaticMeshGround->Init(*m_pDx9, *m_pDx11, _T("Data\\Mesh\\Static\\Ground\\box.x"));
	m_pStaticMeshBSphere->Init(*m_pDx9, *m_pDx11, _T("Data\\Collision\\Sphere.x"));
	m_pStaticMeshBBox->Init(*m_pDx9, *m_pDx11, _T("Data\\Collision\\Box.x"));
	m_pStaticMeshWall->Init(*m_pDx9, *m_pDx11, _T("Data\\Collision\\Box.x"));

	// 複数の壁オブジェクトを生成し、vectorに追加
	const float STAGE_HALF_SIZE_X = 10.0f;
	const float STAGE_HALF_SIZE_Z = 100.0f;
	const float WALL_HEIGHT = 10.0f;
	const float WALL_THICKNESS = 0.5f;

	m_pGround->AttachMesh(*m_pStaticMeshGround);



	const float STAGE_FULL_SIZE_X = STAGE_HALF_SIZE_X * 2.0f;
	const float STAGE_FULL_SIZE_Z = STAGE_HALF_SIZE_Z * 2.0f;
	const float GROUND_THICKNESS = 0.5f;
	m_pGround->SetScale(STAGE_FULL_SIZE_X, GROUND_THICKNESS, STAGE_FULL_SIZE_Z);
	m_pGround->SetPosition(0.0f, -GROUND_THICKNESS / 2.0f, 0.0f);
	m_pGround->CreateBBoxForMesh(*m_pStaticMeshGround);

	m_pPlayer->SetPosition(0.f, 0.f, 13.f);
}

void CGameMain::Update()
{
	float delta_time = 1.0f / 60.0f;


	m_pGround->Update();
	m_pPlayer->Update();


	if (m_pGameMainTime)
	{
		m_pGameMainTime->Update();
	}

	m_pPlayer->UpdateBBox();
	m_pPlayer->UpdateBSpherePos();

	BoundingBox* playerBBox = m_pPlayer->GetBBox();
	BoundingBox* groundBBox = m_pGround->GetBBox();

	if (playerBBox && groundBBox)
	{
		float targetPlayerY = groundBBox->GetMaxPosition().y + (playerBBox->GetSize().y / 2.0f);
		CPlayer* playerInstance = dynamic_cast<CPlayer*>(m_pPlayer);

		if (playerInstance && playerInstance->GetPosition().y <= targetPlayerY + 0.01f && playerInstance->GetVelocity().y < 0)
		{
			D3DXVECTOR3 playerPos = playerInstance->GetPosition();
			playerPos.y = targetPlayerY;
			playerInstance->SetPosition(playerPos.x, playerPos.y, playerPos.z);
			playerInstance->SetVelocityY(0.0f);
			playerInstance->SetIsGrounded(true);
			playerInstance->SetIsJumping(false);
		}
	}

	if (m_useFirstPersonCamera)
	{
		D3DXVECTOR3 playerPos = m_pPlayer->GetPosition();
		float playerRotY = m_pPlayer->GetRotation().y;

		const float EYE_HEIGHT_OFFSET = 0.5f;

		m_Camera.vPosition = playerPos + D3DXVECTOR3(0.0f, EYE_HEIGHT_OFFSET, 0.0f);

		D3DXMATRIX mRotationY;
		D3DXMatrixRotationY(&mRotationY, playerRotY);

		D3DXVECTOR3 forwardVec(0.0f, 0.0f, 1.0f);
		D3DXVec3TransformCoord(&forwardVec, &forwardVec, &mRotationY);

		const float LOOK_DISTANCE = 1.0f;
		m_Camera.vLook = m_Camera.vPosition + forwardVec * LOOK_DISTANCE;

		m_Camera.vUp = D3DXVECTOR3(0.0f, 1.0f, 0.0f);
	}



#ifdef _DEBUG
	RightImGuiPos();
	CameraImGuiPos();

	ImGui::Begin("Editor");

	static bool saved = false;
	static float save_message_timer = 0.0f; // メッセージ表示用のタイマー


	ImGui::End();
#endif //DEBUG
}

void CGameMain::Draw()
{
	Camera();
	Projection();

	m_pGround->Draw(m_mView, m_mProj, m_Light, m_Camera);
	m_pPlayer->Draw(m_mView, m_mProj, m_Light, m_Camera);


	TCHAR timeText[256];
	if (m_pGameMainTime)
	{
		if (m_pGameMainTime->IsTimeUp()) {
			_stprintf_s(timeText, _T("Time: 0.00 "));
			m_pDbgText->SetColor(0.0f, 1.0f, 0.0f);
		}
		else {
			_stprintf_s(timeText, _T("Time: %.2f"), m_pGameMainTime->GetRemainingTime());
			m_pDbgText->SetColor(0.0f, 1.0f, 1.0f);
		}
		m_pDbgText->Render(timeText, 10, 30);
	}
}

HRESULT CGameMain::LoadData()
{
	return S_OK;
}

void CGameMain::Camera()
{
	D3DXVECTOR3 cam_pos = m_Camera.vPosition;
	D3DXVECTOR3 cam_look = m_Camera.vLook;
	D3DXVECTOR3 vUpVec(0.0f, 1.0f, 0.0f);

	D3DXMatrixLookAtLH(
		&m_mView,
		&cam_pos, &cam_look, &vUpVec);
}

void CGameMain::Projection()
{
	float fov_y = static_cast<FLOAT>(D3DXToRadian(45.0));
	float aspect = static_cast<FLOAT>(WND_W) / static_cast<FLOAT>(WND_H);
	float near_z = 0.1f;
	float far_z = 100.0f;

	D3DXMatrixPerspectiveFovLH(
		&m_mProj,
		fov_y,
		aspect,
		near_z,
		far_z);
}

void CGameMain::ThirdPersonCamera(CAMERA* pCamera, const D3DXVECTOR3& TargetPos, float TargetRotY)
{
	D3DXVECTOR3 vecAxisZ(0.f, 0.f, 1.f);
	D3DXMATRIX mRotationY;
	D3DXMatrixRotationY(&mRotationY, TargetRotY);
	D3DXVec3TransformCoord(&vecAxisZ, &vecAxisZ, &mRotationY);

	pCamera->vPosition = TargetPos;
	pCamera->vLook = TargetPos;

	pCamera->vPosition -= vecAxisZ * 4.f;
	pCamera->vLook += vecAxisZ * 3.f;

	pCamera->vPosition.y += 1.f;
	pCamera->vLook.y += 0.5f;
}

void CGameMain::RightImGuiPos()
{
	ImGui::Begin("Light Settings");
	ImGui::Text(JAPANESE("ライト位置調整:"));
	ImGui::SliderFloat3(JAPANESE("位置"), (float*)&m_debugLightPosition, -10.0f, 10.0f, "X:%.1f Y:%.1f Z:%.1f");
	ImGui::End();

	m_Light.vDirection = m_debugLightPosition;
}

void CGameMain::CameraImGuiPos()
{
	ImGui::Begin("Camera Settings");
	ImGui::Text(JAPANESE("カメラモード:"));
	if (ImGui::Checkbox(JAPANESE("一人称カメラを有効にする"), &m_useFirstPersonCamera))
	{
		if (!m_useFirstPersonCamera) {
			m_debugCameraPosition = m_Camera.vPosition;
			m_debugCameraLook = m_Camera.vLook;
		}
	}

	if (!m_useFirstPersonCamera) {
		ImGui::Text(JAPANESE("カメラ位置調整 (デバッグモード):"));
		if (ImGui::SliderFloat3(JAPANESE("カメラ位置"), (float*)&m_debugCameraPosition, -30.f, 30.f, "X:%.1f Y:%.1f Z:%.1f"))
		{
			m_Camera.vPosition = m_debugCameraPosition;
		}

		ImGui::Text(JAPANESE("カメラ視点調整 (デバッグモード):"));
		if (ImGui::SliderFloat3(JAPANESE("カメラ視点"), (float*)&m_debugCameraLook, -30.f, 30.f, "X:%.1f Y:%.1f Z:%.1f"))
		{
			m_Camera.vLook = m_debugCameraLook;
		}
	}
	ImGui::End();
}



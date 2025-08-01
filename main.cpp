#include <Novice.h>
#include <math.h>
#include <cmath>


const char kWindowTitle[] = "LC1D_10_キムラ_レオ_タイトル";

// 4x4行列の構造体
struct Matrix4x4 {
	float m[4][4];

	static Matrix4x4 Identity() {
		Matrix4x4 mat;
		for (int i = 0; i < 4; ++i) mat.m[i][i] = 1.0f;
		return mat;
	}

};

struct Vector3
{
	float x;
	float y;
	float z;
};


//==============================================================
// 関数の作成
//==============================================================

Matrix4x4 MultiplyMatrix(const Matrix4x4& a, const Matrix4x4& b) {
	Matrix4x4 result{};
	for (int i = 0; i < 4; ++i) {         // aの行
		for (int j = 0; j < 4; ++j) {     // bの列
			for (int k = 0; k < 4; ++k) {
				result.m[i][j] += a.m[i][k] * b.m[k][j];
			}
		}
	}
	return result;
}

Matrix4x4 MakeAffineMatrix(const Vector3& scale, const Vector3& rotate, const Vector3& translate) {
	// スケーリング行列
	Matrix4x4 scaleMatrix = Matrix4x4::Identity();
	scaleMatrix.m[0][0] = scale.x;
	scaleMatrix.m[1][1] = scale.y;
	scaleMatrix.m[2][2] = scale.z;

	// 回転角（ラジアン）に基づく三軸回転行列
	float cx = cosf(rotate.x);
	float sx = sinf(rotate.x);
	float cy = cosf(rotate.y);
	float sy = sinf(rotate.y);
	float cz = cosf(rotate.z);
	float sz = sinf(rotate.z);

	// X軸回転
	Matrix4x4 rotateX = Matrix4x4::Identity();
	rotateX.m[1][1] = cx;
	rotateX.m[1][2] = -sx;
	rotateX.m[2][1] = sx;
	rotateX.m[2][2] = cx;

	// Y軸回転
	Matrix4x4 rotateY = Matrix4x4::Identity();
	rotateY.m[0][0] = cy;
	rotateY.m[0][2] = sy;
	rotateY.m[2][0] = -sy;
	rotateY.m[2][2] = cy;

	// Z軸回転
	Matrix4x4 rotateZ = Matrix4x4::Identity();
	rotateZ.m[0][0] = cz;
	rotateZ.m[0][1] = -sz;
	rotateZ.m[1][0] = sz;
	rotateZ.m[1][1] = cz;

	// 平行移動行列
	Matrix4x4 translateMatrix = Matrix4x4::Identity();
	translateMatrix.m[0][3] = translate.x;
	translateMatrix.m[1][3] = translate.y;
	translateMatrix.m[2][3] = translate.z;

	// 回転行列 = Z * Y * X（この順で掛ける）
	Matrix4x4 rotationMatrix = MultiplyMatrix(rotateZ, MultiplyMatrix(rotateY, rotateX));

	// アフィン変換行列 = 平行移動 * 回転 * スケーリング
	Matrix4x4 affineMatrix = MultiplyMatrix(translateMatrix, MultiplyMatrix(rotationMatrix, scaleMatrix));

	return affineMatrix;
}

static const int kColumWidth = 60;
static const int kRowHeight = 20;



void MatrixScreenPrintf(int x, int y, const Matrix4x4& matrix, const char* label) {

	Novice::ScreenPrintf(x, y, "%s", label);

	for (int row = 0; row < 4; ++row) {

		for (int column = 0; column < 4; ++column) {

			Novice::ScreenPrintf(
				x + column * kColumWidth, (y + row * kRowHeight) + 20, "%6.02f", matrix.m[row][column]
			);

		}

	}

}


// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	//==============================================================
	// 宣言と初期化
	//==============================================================
	Vector3 scale = { 1.2f,0.79f,-2.1f };
	Vector3 rotate{ 0.4f,1.43f,-0.8f };
	Vector3 translate{ 2.7f,-4.15f,1.57f };
	
	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		
		Matrix4x4 worldMatrix = MakeAffineMatrix(scale, rotate, translate);

		// 作った関数に数値を代入する
		

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		// 計算した数値を関数で表示する
		MatrixScreenPrintf(0, 0, worldMatrix, "worldMatrix");
		
		


		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}

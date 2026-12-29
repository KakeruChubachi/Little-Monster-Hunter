#pragma once

/*アニメ1つ分のデータ(ファイルのハンドル、アタッチ番号、総時間)*/
struct AnimData
{
	int handle = -1;//アニメのファイルのハンドル
	int attach = -1;//アニメのアタッチ番号
	float totalTime = 0.0f;//アニメの総時間
};


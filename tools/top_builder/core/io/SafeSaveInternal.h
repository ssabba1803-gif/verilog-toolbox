#pragma once
#include <QString>

namespace top {
namespace savedetail {

// 저장할 폴더(없으면 오류). Windows에서 같은 폴더가 CP949로 표현되지 않으면
// 시스템 임시 폴더를 쓴다.
bool tempDirFor(const QString& finalPath, QString& tempDir, QString& error);

// 임시 파일 이름(같은 폴더 안에서만 충돌하지 않으면 된다).
QString uniqueTempName();

// 임시 파일을 최종 경로로 원자적으로 교체한다. 실패 시 오류 문장을 채운다.
bool replaceFile(const QString& tempPath, const QString& finalPath,
                 QString& error);

}  // namespace savedetail
}  // namespace top

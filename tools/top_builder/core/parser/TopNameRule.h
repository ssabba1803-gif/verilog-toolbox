#pragma once
#include <QString>
#include <QVector>
#include "types/NetInfo.h"
#include "types/TopModel.h"

namespace top {

// Top 모듈명(GUI 입력, 기본 top)으로 쓸 수 있는지 검사한다.
// 문제가 없으면 빈 문자열, 있으면 안내 문장을 돌려준다.
QString topModuleNameError(const QString& name);

// 폴더 경로의 마지막 디렉터리 이름을 Top 모듈명 기본값으로 쓴다.
// 식별자에 못 쓰는 문자는 '_'로 바꾸고, 빈약·숫자 시작·키워드는 안전하게 보정한다.
QString defaultTopNameFromFolder(const QString& folderPath);

// 파일명에서 뽑은 모듈명(<모듈명>) 검사. 문제가 없으면 빈 문자열.
QString moduleTypeNameError(const QString& name);

// Top 모듈명이 Top Net Name·인스턴스 이름·서브모듈 이름과 겹치는지 본다.
QString topNameClashError(const QString& name,
                          const QVector<ModuleSource>& modules,
                          const QVector<NetInfo>& nets);

}  // namespace top

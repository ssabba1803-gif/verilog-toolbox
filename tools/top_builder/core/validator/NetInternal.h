#pragma once
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/NetInfo.h"
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {
namespace netdetail {

void addNetError(QVector<SourceError>& errors, const QString& file, int row,
                 const char* col, const QString& cause,
                 const QString& action,
                 toolbox::ErrorTarget target =
                     toolbox::ErrorTarget::ExcelFile);

// net.uses에서 서브모듈 방향(subDirection)이 dir인 개수를 센다.
int countSubDir(const NetInfo& net, const QString& dir);

// net의 첫 사용 행 위치로 오류를 추가한다.
void reportAtFirst(const NetInfo& net, QVector<SourceError>& errors,
                   const QString& cause, const QString& action,
                   toolbox::ErrorTarget target =
                       toolbox::ErrorTarget::ExcelFile);

// 모듈 행 전체에서 네트 그룹과 파라미터를 모은다(처음 나온 순서 유지).
// 비트 슬라이스는 기본 이름(netBase)으로 묶고, spanHi·sliced를 채운다.
struct Collected {
  QVector<NetInfo> nets;
  QStringList params;
};
Collected collectNets(const QVector<ModuleSource>& modules);

// concat 행의 항목(net[bits])을 일반 네트 사용처처럼 Collected에 더한다.
void addConcatUses(Collected& out, QMap<QString, int>& indexByName,
                   const ModuleSource& m);

// 타입·폭 일치 검사. 문제가 있으면 true(드라이버 검사는 건너뛴다).
bool checkTypeAndWidth(const NetInfo& net, QVector<SourceError>& errors);

// 슬라이스 네트: 타입·조각 폭을 검사하고 선언 폭(spanHi)을 정한다.
// 문제가 있으면 false.
bool finalizeSlicedNet(NetInfo& net, QVector<SourceError>& errors);

// 슬라이스 네트: 겹치는 드라이버와 부분 비트 연결을 검사한다.
void checkSlicedNet(const NetInfo& net, QVector<SourceError>& errors);

// 네트 이름이 모듈 인스턴스 이름과 겹치면 오류.
void checkNetNameClashes(const QVector<NetInfo>& nets,
                         const QVector<ModuleSource>& modules,
                         QVector<SourceError>& errors);

// 네트 이름이 폭 식 파라미터 이름과 겹치면 오류.
void checkParamNameClashes(const QVector<NetInfo>& nets,
                           const QStringList& params,
                           QVector<SourceError>& errors);

// input 네트: 서브모듈 output이 물리면 오류.
void checkInputNet(const NetInfo& net, QVector<SourceError>& errors);

// output 네트: 드라이버(서브모듈 output)가 정확히 1개여야 한다.
void checkOutputNet(const NetInfo& net, QVector<SourceError>& errors);

// wire: 드라이버 정확히 1개 + 로드 1개 이상이어야 한다.
void checkWireNet(const NetInfo& net, QVector<SourceError>& errors);

}  // namespace netdetail
}  // namespace top

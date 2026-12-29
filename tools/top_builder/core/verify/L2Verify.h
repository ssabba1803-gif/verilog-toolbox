#pragma once
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>
#include <atomic>
#include "SimTools.h"
#include "types/BuildResult.h"

namespace top::verify {

// L2 스텁 연결 시뮬레이션 결과(생성만 한 경우 ran=false).
struct L2Result {
  bool emitted = false;
  bool ran = false;
  bool skipped = false;
  bool pass = false;
  bool cancelled = false;
  bool widthUnresolved = false;
  int passChecks = 0;
  int failChecks = 0;
  int constPass = 0;
  int constFail = 0;
  int netPass = 0;
  int netFail = 0;
  int skippedBits = 0;
  int driverGroups = 0;
  QString topModule;
  QString tbFileName;
  QString tbText;      // 자체 포함 TB(검증용 스텁 모듈 + 테스트벤치)
  QString log;         // 시뮬레이터 출력 또는 SKIP 안내
  QString statusText;  // "PASS 114/0" · "SKIP (simulator not installed)"
  QString errorText;
  QStringList unresolvedNotes;
};

// 검증용 스텁: 출력 포트를 reg로 바꿔 TB가 계층 참조로 직접 구동한다.
QString l2StubText(const ModuleSource& module, const QStringList& params);
QMap<QString, QString> buildL2Stubs(const QVector<ModuleSource>& modules,
                                    const QStringList& params);

// top.v와 Excel 기준표로 walking-one L2 TB를 생성한다(시뮬레이터 불필요).
L2Result generateL2Tb(const QString& topName, const BuildResult& excel,
                      const QString& topCode);

// 도구가 있으면 iverilog/vvp로 생성한 TB를 실제 실행한다.
L2Result runL2Verify(const QString& topName, const BuildResult& excel,
                     const QString& topCode, int timeoutMs = 60000);

// 테스트에서 도구 유무를 주입할 수 있는 변형.
L2Result runL2VerifyWithTools(const QString& topName,
                              const BuildResult& excel,
                              const QString& topCode,
                              const toolbox::SimTools& tools,
                              int timeoutMs = 60000);

// cancel이 true가 되면 실행 중인 시뮬레이터 프로세스를 종료한다.
L2Result runL2VerifyCancelable(const QString& topName,
                               const BuildResult& excel,
                               const QString& topCode,
                               const toolbox::SimTools& tools,
                               const std::atomic<bool>* cancel,
                               int timeoutMs = 60000);

QString l2ReportText(const L2Result& r);
QString l2TbFileName(const QString& topName);

}  // namespace top::verify

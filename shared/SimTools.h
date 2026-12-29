#pragma once
#include <QString>
#include <QStringList>
#include <atomic>

namespace toolbox {

// 로컬 Verilog 시뮬레이터 감지·실행 공통 헬퍼(iverilog/vvp/verilator).
// 도구가 없으면 호출자가 SKIP 분기로 안전하게 처리하도록 값만 돌려준다.
struct SimTools {
  QString iverilog;
  QString vvp;
  QString verilator;
  bool ok = false;  // iverilog + vvp 모두 있음
  bool hasVerilator = false;
};

struct SimProcResult {
  bool started = true;
  bool timedOut = false;
  bool cancelled = false;  // 취소 플래그로 중간 종료시킴
  bool ok = false;      // 정상 종료 + 종료 코드 0
  int exitCode = -1;
  QString output;       // stdout + stderr 합침
};

// PATH(QStandardPaths)에서 도구 실행 파일을 찾는다.
SimTools locateSimTools();

// 도구 미설치 시 UI·CLI가 보여 줄 안내 문구(한국어, 설치 안내 포함).
QString missingToolsMessage();

// 프로그램을 인자 목록으로 실행하고 timeoutMs 안에 끝나면 결과를 돌려준다.
// 시간 초과면 프로세스를 종료하고 timedOut=true로 표시한다.
SimProcResult runSimProcess(const QString& program, const QStringList& args,
                            const QString& workDir, int timeoutMs);

// cancel이 true가 되면 실행 중인 프로세스를 강제 종료하고 cancelled=true.
SimProcResult runSimProcessCancelable(const QString& program,
    const QStringList& args, const QString& workDir, int timeoutMs,
    const std::atomic<bool>* cancel);

}  // namespace toolbox

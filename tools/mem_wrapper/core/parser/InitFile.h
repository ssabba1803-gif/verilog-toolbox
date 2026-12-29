#pragma once
#include <QString>
#include <QStringList>

namespace mem {

struct InitValues {
  QStringList words;   // 정규화 전 16진수 단어
  bool fromCoe = false;
};

// .hex 본문($readmemh: 16진수 토큰, // 주석 허용)을 읽는다.
// maxWords>0이면 값을 그 수를 넘는 순간 중단하고 tooMany=true.
bool parseHexText(const QString& text, InitValues& out,
                  QString& cause, QString& action, int maxWords = -1,
                  bool* tooMany = nullptr);

// .coe 본문(memory_initialization_radix=16)을 읽는다.
bool parseCoeText(const QString& text, InitValues& out,
                  QString& cause, QString& action, int maxWords = -1,
                  bool* tooMany = nullptr);

QString formatHex(const QStringList& words);
QString formatCoe(const QStringList& words);

// Width 비트에 맞게 대문자 16진수 자릿수로 채우고, 넘치면 오류.
bool normalizeWords(QStringList& words, int width, QString& cause);
int digitCountFor(int width);

// 파일 하나(.hex 또는 .coe)를 반대 형식으로 변환해 같은 폴더에 저장한다.
bool convertInitFile(const QString& path, QString& outPath, QString& error);

}  // namespace mem

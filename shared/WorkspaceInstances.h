#pragma once
#include <QJsonArray>
#include <QJsonValue>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVector>

namespace toolbox {

// Top Builder 인스턴스 설정 한 항목(파일명 기준). 작업 .json의
// "topBuilder.instances" 배열에 저장되며, 없으면 예전 파일 그대로 읽힌다.
struct TopInstanceEntry {
  QString file;
  int count = 1;
  QStringList names;            // 사용자 지정 이름(빈 칸은 자동 이름)
  bool autoNumber = false;
  bool shareClockReset = true;
  bool bypass = false;          // 켜면 <모듈명>_bypass로 인스턴스 대체
};

// 작업 파일 64KB 상한 안에서 허용하는 최대 인스턴스 수·항목 수.
inline constexpr int kMaxTopInstances = 16;
inline constexpr int kMaxTopInstanceEntries = 64;

QJsonArray topInstancesToJson(const QVector<TopInstanceEntry>& entries);
bool topInstancesFromJson(const QJsonValue& value,
                          QVector<TopInstanceEntry>& out, QString& error);
QVariantList topInstancesToVariant(const QVector<TopInstanceEntry>& entries);
QVector<TopInstanceEntry> topInstancesFromVariant(const QVariantList& list);

}  // namespace toolbox

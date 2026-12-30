#pragma once
#include <QHash>
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/StubTypes.h"

namespace stub {

// ANSI 포트 목록(content) 전체를 해석한다.
void parseAnsiPorts(const QString& content,
                    const QHash<QString, int>& params,
                    QVector<Port>& ports);
// 비ANSI 본문에서 direction 선언을 찾아 name->Port 맵을 만든다.
QHash<QString, Port> parseBodyPorts(const QString& body,
                                    const QHash<QString, int>& params);
// "parameter W = 8, ..." 조각에서 이름=값을 params에 채운다.
void collectParams(const QString& list, QHash<QString, int>& params);
// 본문의 parameter/localparam 선언문을 원문 그대로 모으고 값도 읽는다.
void collectBodyDecls(const QString& body, QHash<QString, int>& params,
                      QStringList& decls);
QString firstIdent(const QString& s);

}  // namespace stub

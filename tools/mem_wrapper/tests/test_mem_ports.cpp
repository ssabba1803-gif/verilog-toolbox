#include <gtest/gtest.h>
#include "api/MemBuilder.h"
#include "mem_designs.h"

using memtest::hasError;

TEST(MemPorts, BlankRolesAutoMapInTableOrder) {
  mem::Design d = memtest::sram1p();
  for (mem::RawPort& p : d.rawPorts) { p.role.clear(); }
  mem::MemResult r;
  ASSERT_TRUE(mem::buildFromDesign(d, r)) << r.errorText().toStdString();
  ASSERT_EQ(r.ports.size(), 6);
  EXPECT_EQ(r.ports.at(0).role, QString("clka"));
  EXPECT_EQ(r.ports.at(1).role, QString("ena"));
  EXPECT_EQ(r.ports.at(2).role, QString("wea"));
  EXPECT_EQ(r.ports.at(3).role, QString("addra"));
  EXPECT_EQ(r.ports.at(4).role, QString("dina"));
  EXPECT_EQ(r.ports.at(5).role, QString("douta"));
  EXPECT_TRUE(r.ports.at(0).roleAuto);
}

TEST(MemPorts, UnknownRoleRejected) {
  mem::Design d = memtest::sram1p();
  d.rawPorts[5].role = "foo";
  mem::MemResult r;
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "쓰지 않는 IP 포트")) << memtest::errorCauses(r)
                                                         .toStdString();
  EXPECT_TRUE(r.errorText().contains("[Excel 파일 수정]"));
}

TEST(MemPorts, MissingRequiredRoleRejected) {
  mem::Design d = memtest::sram1p();
  d.rawPorts.removeAt(2);
  mem::MemResult r;
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "필수 Role 'wea'")) << memtest::errorCauses(r)
                                                      .toStdString();
  d = memtest::sram1p();
  d.rawPorts.removeAt(3);
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "필수 Role 'addra'"));
}

TEST(MemPorts, DirectionAndWidthMismatch) {
  mem::MemResult r;
  mem::Design d = memtest::sram1p();
  d.rawPorts[5].direction = "input";
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "output 포트입니다")) << memtest::errorCauses(r)
                                                         .toStdString();
  d = memtest::sram1p();
  d.rawPorts[4].bitDepth = "4";
  EXPECT_FALSE(mem::buildFromDesign(d, r));
  EXPECT_TRUE(hasError(r, "폭 불일치")) << memtest::errorCauses(r)
                                                .toStdString();
  EXPECT_TRUE(hasError(r, "8비트여야"));
}

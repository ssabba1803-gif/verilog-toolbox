#pragma once
#include <gtest/gtest.h>
#include <iostream>
#include <string>
#include <vector>
#include "api/FolderSyntaxCheck.h"
#include "api/HierarchyExtractor.h"

namespace hvtest {

struct Context {
  int passed = 0;
  int failed = 0;
  void check(bool cond, const std::string& msg) {
    if (cond) {
      passed++;
      return;
    }
    failed++;
    std::cerr << "  FAIL: " << msg << "\n";
  }
};

std::string caseDir(const std::string& name);
hv::ScanConfig folderConfig(const std::string& name,
                            const std::string& top = "");
const hv::HierarchyNode* findNode(const hv::HierarchyResult& r,
                                  const std::string& path);
bool hasNode(const hv::HierarchyResult& r, const std::string& path);
bool hasItem(const std::vector<std::string>& v, const std::string& s);
bool hasDiag(const hv::HierarchyResult& r, const std::string& file,
             int line);
bool hasUnconnected(const hv::HierarchyResult& r, const std::string& path,
                    const std::string& reason);
int countSeverity(const std::vector<hv::DiagnosticItem>& d,
                  const std::string& sev);

}  // namespace hvtest

#define HV_TEST(name) \
  static void name(hvtest::Context& ctx); \
  TEST(HierCore, name) { \
    hvtest::Context ctx; \
    name(ctx); \
    EXPECT_EQ(ctx.failed, 0) << "failed checks: " << ctx.failed; \
  } \
  static void name(hvtest::Context& ctx)

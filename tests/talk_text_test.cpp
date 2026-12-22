#include "talk_text.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

using talkjam::convert;
using talkjam::split_chunks;

static int g_fail = 0;

static void expect_ok(const std::string& in, const std::string& want) {
  std::string out, err;
  if (!convert(in, out, err)) {
    std::printf("FAIL convert(%s): unexpected error: %s\n", in.c_str(), err.c_str());
    g_fail++;
    return;
  }
  if (out != want) {
    std::printf("FAIL convert(%s): got '%s' want '%s'\n", in.c_str(), out.c_str(), want.c_str());
    g_fail++;
  }
}

static void expect_err(const std::string& in, const char* want_part) {
  std::string out, err;
  if (convert(in, out, err)) {
    std::printf("FAIL convert(%s): expected error, got '%s'\n", in.c_str(), out.c_str());
    g_fail++;
    return;
  }
  if (!strstr(err.c_str(), want_part)) {
    std::printf("FAIL convert(%s): error '%s' does not contain '%s'\n", in.c_str(), err.c_str(), want_part);
    g_fail++;
  }
}

static size_t utf8_chars(const std::string& s) {
  size_t n = 0;
  for (unsigned char c : s) {
    if ((c & 0xC0) != 0x80) n++;
  }
  return n;
}

int main() {
  expect_ok("KONNICHIWA", "コンニチワ");
  expect_ok("ICHIJAM", "イチジャン");
  expect_ok("HELLO", "HELLO");
  expect_ok("ARIGATOU", "アリガトー");
  expect_ok("KAN'I", "カンイ");
  expect_ok("SHINBUN", "シンブン");
  expect_ok("KITTE", "キッテ");
  expect_ok("MATCHA", "マッチャ");
  expect_ok("SAMBA", "サンバ");
  expect_ok("KONNICHIWA DESU", "コンニチワ デス");
  expect_ok("123 ABC", "123 ABC");
  expect_ok("A", "ア");
  expect_ok("N", "ン");
  expect_ok("\xBA\xDD\xC6\xC1\xDC", "ｺﾝﾆﾁﾜ");
  expect_err("", "empty");
  expect_err("\xE3\x81\x82", "unsupported");
  expect_err(std::string(1025, 'A'), "1024");
  expect_err(std::string(1024, '\xBA'), "1024");

  std::vector<std::string> chunks;
  split_chunks("1234567890123456789012345", chunks);
  if (chunks.size() != 2 || chunks[0].size() != 20 || chunks[1] != "12345") {
    std::printf("FAIL split_chunks plain\n");
    g_fail++;
  }
  split_chunks("コンニチワデス、アリガトウ", chunks);
  for (const auto& c : chunks) {
    if (utf8_chars(c) > 20) {
      std::printf("FAIL split_chunks too long: %s\n", c.c_str());
      g_fail++;
    }
  }

  if (g_fail) {
    std::printf("%d test(s) failed\n", g_fail);
    return 1;
  }
  std::printf("all talk_text tests passed\n");
  return 0;
}

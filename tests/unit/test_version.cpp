/**
 * @file
 *
 * The version the library reports.
 *
 * Copyright 2026 by Corey Pennycuff
 */

#include <gtest/gtest.h>

#include <ghoti.io/dns/dns.h>

#include <string>

TEST(Version, LinkedLibraryMatchesTheHeaders) {
  EXPECT_STREQ(gdns_version_string(), GDNS_VERSION_STRING);
  EXPECT_EQ(gdns_version_number(), GDNS_VERSION_NUMBER);
}

TEST(Version, NumberPacksOneBytePerComponent) {
  EXPECT_EQ(GDNS_MAKE_VERSION(1, 2, 3), 0x010203u);
  EXPECT_EQ(gdns_version_number(),
      GDNS_MAKE_VERSION(GDNS_VERSION_MAJOR, GDNS_VERSION_MINOR,
          GDNS_VERSION_PATCH));
}

TEST(Version, StringBeginsWithTheNumericComponents) {
  const std::string numbers = std::to_string(GDNS_VERSION_MAJOR) + "." +
      std::to_string(GDNS_VERSION_MINOR) + "." +
      std::to_string(GDNS_VERSION_PATCH);
  EXPECT_EQ(std::string(gdns_version_string()).rfind(numbers, 0), 0u);
}

int main(int argc, char ** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}

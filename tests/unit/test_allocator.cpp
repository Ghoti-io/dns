/**
 * @file
 *
 * The default allocator.
 *
 * Copyright 2026 by Corey Pennycuff
 */

#include <gtest/gtest.h>

#include <ghoti.io/dns/dns.h>

#include <ghoti.io/cutil/allocator.h>

TEST(Allocator, DefaultIsCutilsDefault) {
  ASSERT_NE(gdns_allocator_default(), nullptr);
  EXPECT_EQ(gdns_allocator_default(), gcu_allocator_default());
}

int main(int argc, char ** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}

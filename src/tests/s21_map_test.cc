// 1) Related header
#include "components/s21_map.h"
// 2) C system headers
// 3) C++ standard library headers
#include <map>
// 4) other libraries' headers
#include <gtest/gtest.h>
// 5) project's headers.

template <typename Key, typename Value>
void CompareMaps(s21::map<Key, Value> &ActualMap,
                 std::map<Key, Value> &ExpectedMap) {
  EXPECT_EQ(ExpectedMap.size(), ActualMap.size());

  for (auto it = ActualMap.begin(), it2 = ExpectedMap.begin();
       it != ActualMap.end() && it2 != ExpectedMap.end(); ++it, ++it2) {
    EXPECT_EQ(it->key_, it2->first);
    EXPECT_EQ(it->value_, it2->second);
  }

  EXPECT_EQ(ActualMap.empty(), ExpectedMap.empty());
}

TEST(MapTest, At) {
  s21::map<int, std::string> ActualMap = {{1, "one"}, {2, "two"}};

  EXPECT_EQ(ActualMap.at(1), "one");
  EXPECT_EQ(ActualMap.at(2), "two");

  // Modify element through at()
  ActualMap.at(2) = "TWO";
  EXPECT_EQ(ActualMap.at(2), "TWO");

  EXPECT_ANY_THROW(ActualMap.at(4));
}

TEST(MapTest, SquareBracketOperator) {
  s21::map<int, std::string> ActualMap;
  std::map<int, std::string> ExpectedMap;

  ActualMap[1] = "one";
  ActualMap[2] = "two";

  EXPECT_EQ(ActualMap[1], "one");
  EXPECT_EQ(ActualMap[2], "two");

  ExpectedMap[1] = "one";
  ExpectedMap[2] = "TWO";

  // Modify existing element
  ActualMap[2] = "TWO";

  CompareMaps(ActualMap, ExpectedMap);
}

TEST(MapTest, BeginEnd) {
  s21::map<int, std::string> ActualMap = {{1, "one"}, {2, "two"}, {3, "three"}};

  auto it = ActualMap.begin();
  EXPECT_EQ(it->key_, 1);
  EXPECT_EQ(it->value_, "one");
  it++;
  EXPECT_EQ(it->key_, 2);
  EXPECT_EQ(it->value_, "two");
  it++;
  it++;
  EXPECT_EQ(it, ActualMap.end());

  // Test empty map
  s21::map<int, std::string> EmptyMap;
  EXPECT_EQ(EmptyMap.begin(), EmptyMap.end());
}

TEST(MapTest, Clear) {
  s21::map<int, std::string> ActualMap = {{1, "one"}, {2, "two"}};
  std::map<int, std::string> ExpectedMap = {{1, "one"}, {2, "two"}};

  ActualMap.clear();
  ExpectedMap.clear();

  EXPECT_EQ(ActualMap.empty(), true);
  CompareMaps(ActualMap, ExpectedMap);
}

TEST(MapTest, Insert) {
  s21::map<int, std::string> ActualMap;
  std::map<int, std::string> ExpectedMap;

  // Insert using value_type
  auto [it1, success1] = ActualMap.insert({1, "one"});
  EXPECT_TRUE(success1);
  EXPECT_EQ(it1->key_, 1);
  EXPECT_EQ(it1->value_, "one");
  ExpectedMap.insert({1, "one"});

  // Insert duplicate element
  auto [it2, success2] = ActualMap.insert({1, "ONE"});
  EXPECT_FALSE(success2);
  EXPECT_EQ(it2->value_, "one");

  // Insert using key and value
  auto [it3, success3] = ActualMap.insert(2, "two");
  EXPECT_TRUE(success3);
  EXPECT_EQ(it3->key_, 2);
  EXPECT_EQ(it3->value_, "two");
  ExpectedMap.insert({2, "two"});

  CompareMaps(ActualMap, ExpectedMap);
}

TEST(MapTest, InsertOrAssign) {
  s21::map<int, std::string> ActualMap = {{1, "one"}, {2, "two"}};
  std::map<int, std::string> ExpectedMap = {{1, "one"}, {2, "two"}};

  // Insert new element
  auto [it1, success1] = ActualMap.insert_or_assign(3, "three");
  EXPECT_TRUE(success1);
  EXPECT_EQ(it1->key_, 3);
  EXPECT_EQ(it1->value_, "three");
  ExpectedMap.insert_or_assign(3, "three");

  // Assign to existing element
  auto [it2, success2] = ActualMap.insert_or_assign(2, "TWO");
  EXPECT_FALSE(success2);
  EXPECT_EQ(it2->key_, 2);
  EXPECT_EQ(it2->value_, "TWO");
  ExpectedMap.insert_or_assign(2, "TWO");

  CompareMaps(ActualMap, ExpectedMap);
}

TEST(MapTest, Erase) {
  s21::map<int, std::string> ActualMap = {
      {1, "one"}, {2, "two"}, {3, "three"}, {4, "four"}};
  std::map<int, std::string> ExpectedMap = {
      {1, "one"}, {2, "two"}, {3, "three"}, {4, "four"}};

  // Find and erase element with key 3
  auto it = ActualMap.find(3);
  ActualMap.erase(it);
  ExpectedMap.erase(3);

  CompareMaps(ActualMap, ExpectedMap);

  EXPECT_FALSE(ActualMap.contains(3));

  // Erase first and last elements
  it = ActualMap.find(1);
  ActualMap.erase(it);
  it = ActualMap.find(4);
  ActualMap.erase(it);

  ExpectedMap.erase(1);
  ExpectedMap.erase(4);

  CompareMaps(ActualMap, ExpectedMap);
}

TEST(MapTest, Swap) {
  s21::map<int, std::string> ActualMap1 = {{1, "one"}, {2, "two"}};
  s21::map<int, std::string> ActualMap2 = {
      {3, "three"}, {4, "four"}, {5, "five"}};

  std::map<int, std::string> ExpectedMap1 = {{1, "one"}, {2, "two"}};
  std::map<int, std::string> ExpectedMap2 = {
      {3, "three"}, {4, "four"}, {5, "five"}};

  ActualMap1.swap(ActualMap2);

  CompareMaps(ActualMap1, ExpectedMap2);
  CompareMaps(ActualMap2, ExpectedMap1);
}

TEST(MapTest, Contains) {
  s21::map<int, std::string> ActualMap = {{1, "one"}, {2, "two"}, {3, "three"}};

  EXPECT_TRUE(ActualMap.contains(1));
  EXPECT_TRUE(ActualMap.contains(2));
  EXPECT_TRUE(ActualMap.contains(3));

  EXPECT_FALSE(ActualMap.contains(0));
  EXPECT_FALSE(ActualMap.contains(4));
  EXPECT_FALSE(ActualMap.contains(-1));
}

TEST(MapTest, Merge) {
  s21::map<int, std::string> ActualMap1 = {{1, "one"}, {2, "two"}};
  s21::map<int, std::string> ActualMap2 = {
      {3, "three"}, {4, "four"}, {5, "five"}};

  std::map<int, std::string> ExpectedMap1 = {{1, "one"}, {2, "two"}};
  std::map<int, std::string> ExpectedMap2 = {
      {3, "three"}, {4, "four"}, {5, "five"}};

  ActualMap1.merge(ActualMap2);
  ExpectedMap1.merge(ExpectedMap2);

  CompareMaps(ActualMap1, ExpectedMap1);
}

TEST(MapTest, MaxSize) {
  s21::map<int, std::string> ActualMap1 = {{1, "one"}, {2, "two"}};

  EXPECT_TRUE(ActualMap1.max_size());
}

TEST(MapTest, MoveOperator) {
  s21::map<int, std::string> ActualMap1 = {{1, "one"}, {2, "two"}};
  s21::map<int, std::string> ActualMap2;

  std::map<int, std::string> ExpectedMap1 = {{1, "one"}, {2, "two"}};
  ActualMap2 = std::move(ActualMap1);

  CompareMaps(ActualMap2, ExpectedMap1);
}

TEST(MapTest, CopyOperator) {
  s21::map<int, std::string> ActualMap1 = {{1, "one"}, {2, "two"}};
  s21::map<int, std::string> ActualMap2;

  std::map<int, std::string> ExpectedMap1 = {{1, "one"}, {2, "two"}};

  ActualMap2 = ActualMap1;

  CompareMaps(ActualMap2, ExpectedMap1);
}

TEST(MapTest, MoveConstruction) {
  s21::map<int, std::string> ActualMap1 = {{1, "one"}, {2, "two"}};
  s21::map<int, std::string> ActualMap2(std::move(ActualMap1));

  std::map<int, std::string> ExpectedMap1 = {{1, "one"}, {2, "two"}};

  CompareMaps(ActualMap2, ExpectedMap1);
}

TEST(MapTest, CopyConstruction) {
  s21::map<int, std::string> ActualMap1 = {{1, "one"}, {2, "two"}};
  s21::map<int, std::string> ActualMap2(ActualMap1);

  std::map<int, std::string> ExpectedMap1 = {{1, "one"}, {2, "two"}};

  CompareMaps(ActualMap2, ExpectedMap1);
}

TEST(MapTest, InsertMany) {
  s21::map<int, std::string> ActualMap1;

  std::map<int, std::string> ExpectedMap1 = {{1, "one"}, {2, "two"}};

  ActualMap1.insert_many(std::make_pair(1, "one"), std::make_pair(2, "two"));

  CompareMaps(ActualMap1, ExpectedMap1);
}

TEST(MapTest, EraseLeafNode) {
  s21::map<int, std::string> ActualMap;

  ActualMap.insert(50, "root");
  ActualMap.insert(30, "left");

  auto it = ActualMap.find(30);
  ActualMap.erase(it);

  EXPECT_FALSE(ActualMap.contains(30));
  EXPECT_TRUE(ActualMap.contains(50));
  EXPECT_EQ(ActualMap.size(), 1);
}

TEST(MapTest, EraseEmptyMap) {
  s21::map<int, std::string> ActualMap;

  auto it = ActualMap.end();
  ActualMap.erase(it);

  EXPECT_TRUE(ActualMap.empty());
  EXPECT_EQ(ActualMap.size(), 0);
}
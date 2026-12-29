#include <functional>
#include <random>
#include <type_traits>

#include <gtest/gtest.h>

#include <avl/avl.hpp>
#include <redblack/rb_tree.hpp>
#include <tree_common.hpp>
#include <tree_wrapper.hpp>

#include <my_asserts.hpp>
#include "test_allocator.hpp"
#include "verificators/bst_verificator.hpp"
#include "verificators/redblack/checker.hpp"

namespace requirements {

template<typename T>
concept TestContext = requires(T a) {
  typename T::tree_type;
  typename T::test_type;
  { a.Verify(std::declval<typename T::test_type>()) } -> std::convertible_to<void>;
};
} // namespace requirements

template<trees::requirements::TreeType Tree, typename Verificator, typename ValueGenerator>
class FuzzingHelper {
public:
  using tree_type = Tree;
  using test_type = trees::tree_wrapper_t<Tree>;
  using baseline_stl_type = std::set<typename Tree::key_type>;
  using value_generator_type = ValueGenerator;
  using verificator_type = Verificator;

  value_generator_type value_generator;

  void Verify(const test_type& tree) const noexcept {
    try {
      bst_verificator_(tree);
      verificator_(tree);
    } catch(const ::my_stl_tests::TestException& e) {
      
    }
  }
private:
  verificator_type verificator_;
  tree_check::BstVerificator<test_type> bst_verificator_;
};

template<typename Value>
using TestRbSetType = trees::redblack::rb_tree_t<Value, Value, std::less<Value>, trees::Identity<Value>, tree_check::TestAllocator<Value>>;

template<typename Value>
using RbSetFuzzingHelper = FuzzingHelper<
  TestRbSetType<Value>, 
  tree_check::redblack::Verificator<TestRbSetType<Value>>,
  trees::Identity<Value>>;

using TestedImplementations = ::testing::Types<RbSetFuzzingHelper<int>>;
TYPED_TEST_SUITE(FuzzingFixture, TestedImplementations);

template<requirements::TestContext Helper>
class FuzzingFixture : public Helper, public ::testing::Test {

};

TYPED_TEST(FuzzingFixture, ManyInserts) {
  std::srand(0);
  using test_type = typename TestFixture::test_type;
  using baseline_type = typename TestFixture::baseline_stl_type;
  const unsigned max_tests = 1000;
  unsigned curr_tests = 100 + std::max(1U, 
    static_cast<unsigned>(std::rand()) % max_tests);
  try {
    for(unsigned i = 0U; i < curr_tests; ++i) {
      unsigned curr_queries = 500 + (static_cast<unsigned>(std::rand()) % 20);
      test_type tr;
      baseline_type inserted_keys;
      for(unsigned j = 0U; j < curr_queries; ++j) {
        this->Verify(tr);
        int rand_val = rand();
        inserted_keys.insert(rand_val);
        trees::Insert(tr, this->value_generator(rand_val));
        MY_ASSERT_NE(tr.begin, nullptr);
        MY_ASSERT_EQ(tr.projector(tr.begin->value), *inserted_keys.begin());
        MY_ASSERT_EQ(inserted_keys.size(), tr.size);
        //this->Verify(tr);
      }
      trees::Destroy(tr);
    }
  } catch(const my_stl_tests::TestException& e) {
    FAIL() << e.what();
  }
  
}

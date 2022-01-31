#include <stdarg.h>
#include <setjmp.h>
#include <stddef.h>
#include <cmocka.h>
#include <Zp.h>

static void test(void **state)
{
    assert_int_equal(2, 2);
}

static void test_simple_add(void **state)
{
    Zp* z1=zpFromInt(230);
    Zp* z2=zpFromInt(51);
    Zp* z3=zpCopy(z2);
    Zp* zRes=zpFromInt(281);
    zpAdd(z1,z2);
    assert_true(zpEquals(z1,zRes));
    assert_true(zpEquals(z2,z3));
    zpFree(z1);
    zpFree(z2);
    zpFree(z3);
    zpFree(zRes);
}

int main()
{
    const struct CMUnitTest tests[] =
    {
        cmocka_unit_test(test),
        cmocka_unit_test(test_simple_add)
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
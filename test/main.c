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

static void test_hidden_indexes_computation(void **state)
{
    int n=7;
    int nIndexReveal=3;
    int indexReveal[]={0,1,4};
    int nhidden=n-nIndexReveal;
    int hidden[nhidden];
    int k,i,h;
    k=i=h=0;
    while(i<n && k<nIndexReveal){
        while(i<indexReveal[k]){
            hidden[h++]=i++;
        }
        i++;
        k++;
    }
    while (i<n){
        hidden[h++]=i++;
    }
    //for(int j=0;j<nhidden;j++)
    //   print_message("%d ", hidden[j]);
    assert_int_equal(hidden[0],1);
    assert_int_equal(hidden[1],3);
    assert_int_equal(hidden[2],5);
    assert_int_equal(hidden[3],6);
}

int main()
{
    const struct CMUnitTest tests[] =
    {
        cmocka_unit_test(test),
        cmocka_unit_test(test_simple_add),
        cmocka_unit_test(test_hidden_indexes_computation)
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
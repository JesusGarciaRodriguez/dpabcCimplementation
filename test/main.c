#include <stdarg.h>
#include <setjmp.h>
#include <stddef.h>
#include <cmocka.h>
#include <Zp.h>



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

static void test_simple_complete_flow(void **state)
{
    char * seed="SeedForTHeTest_test_simple_complete_flow";
}

/*
	@Test
	public void testCompletePSFlow() throws MSSetupException {
		//Set specific seed for attribute generation
		int seedLength = FIELD_BYTES;
		RAND rng = new RAND();
		rng.clean();
		byte[] raw=new byte[seedLength];
		for (int i=0;i<seedLength;i++) raw[i]=(byte) (i+1);
		rng.seed(seedLength,raw);
		//Generate attributes as random ZpElements and a random epoch.
		Map<String, ZpElement> attributes=new HashMap<>();
		for(String attr:attrNames){
			attributes.put(attr,new ZpElementBLS461(BIG.randomnum(p, rng)));
		}
		ZpElement epoch=new ZpElementBLS461(BIG.randomnum(p, rng));
		//Create a PS-scheme instantiation
		MS psScheme=new PSms();
		//Generate auxArg and setup
		MSauxArg auxArg=new PSauxArg(PAIRING_NAME,attrNames);
		psScheme.setup(nServers,auxArg, seed);
		//KeyGeneration for each server
		MSprivateKey[] serverSK=new MSprivateKey[nServers];
		MSverfKey[] serverVK=new MSverfKey[nServers];
		for(int i=0;i<nServers;i++){
			Pair<MSprivateKey,MSverfKey> keys=psScheme.kg();
			serverSK[i]=keys.getFirst();
			serverVK[i]=keys.getSecond();
		}
		//Obtaining the aggregated verification key
		MSverfKey avk=psScheme.kAggreg(serverVK);
		//Constructing the message for signing (attributes)
		MSmessage mAttr=new PSmessage(attributes,epoch);
		//Signature share for each server
		MSsignature[] signShares=new MSsignature[nServers];
		for(int i=0;i<nServers;i++){
			signShares[i]=psScheme.sign(serverSK[i],mAttr);
		}
		//Combining shares in one signature
		MSsignature signature=psScheme.comb(serverVK, signShares);
		//Verifying the signature
		assertThat(psScheme.verf(avk,mAttr,signature), is(true));
		//Revealed attributes and signed message
		Set<String> revealedAttributesNames=new HashSet<>();
		revealedAttributesNames.add("age");
		Map<String,ZpElement> revAttr=new HashMap<>();
		for(String attr:revealedAttributesNames)
			revAttr.put(attr,attributes.get(attr));
		MSmessage mRevealAttr=new PSmessage(revAttr,epoch);
		String message="TestMessage";
		//Token generation
		//long start=System.currentTimeMillis();
		MSzkToken token=psScheme.presentZKtoken(avk,revealedAttributesNames,mAttr,message,signature);
		//long end=System.currentTimeMillis();
		//System.out.println(end-start);
		//Token verification
		//start=System.currentTimeMillis();
		assertThat(psScheme.verifyZKtoken(token,avk,message,mRevealAttr),is(true));
		//end=System.currentTimeMillis();
		//System.out.println(end-start);
	}
*/

int main()
{
    const struct CMUnitTest tests[] =
    {
        cmocka_unit_test(test_hidden_indexes_computation)
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
#include <iostream>
#include "lrucache.h"
#include <thread>
#include <string.h>
using namespace std;

void make_rand_str(int num, char * buf){
	int i;
	for(i=0; i<10; ++i){
		buf[i] = num + 'A';
	}
	buf[i] = '\0';
}

void tester(UserData * dataArr){
	char buf[11];
	for(int i=0; i<40; ++i){
		make_rand_str(i,buf);
		UserData data;
		data.SignUpId = string(buf);
		data.password = string(buf);
		data.fname= string(buf);
		data.lname = string(buf);
		data.num_accounts =0;
		for(int j=0; j<4; ++j){
        	Account a;
        	a.accountid = -1;
        	a.money= 0;
        	if(j<3)
            	a.accType= string("Checking");
        	else
            	a.accType=string("Saving");
        	data.accounts[j] = a;
    	}	
		dataArr[i] = data;
	}
}

void get_exception_test(){
	LRUCache cache (3);
	UserData * ptr = cache.get("Hello");
	if(ptr == nullptr)
		cout<<"We got nothing in the cache"<<endl;
	UserData data;
	cache.set("Bye", data);
	ptr = cache.get("ByeBye");
	if(ptr == nullptr)
		cout<<"We got nothing in the cache"<<endl;
}


void thread_test1(LRUCache * cache){
	UserData data, data2;
	data.SignUpId = "jirevner";
	data.password = "fwkwgw";
	data.fname = "fwekfwe";
	data.lname = "fmewkger";
	data.num_accounts=0;
	data2.SignUpId = "ewgkrwege";
	data2.password = "fkwege";
	data2.fname = "lfewfew";
	data2.lname = "kfrgwe";
	data2.num_accounts = 0;
	for(int i=0; i< MAX_NUM_ACCOUNTS; ++i){
		Account acc;
		acc.money =-1;
		acc.accountid = i;
		if(i<3)
			acc.accType = "Checking";
		else
			acc.accType = "Saving";
		data.accounts[i] = acc;
		data2.accounts[i] = acc;
	}
	cache->set("BYE", data);
	cache->print_cache();
	cache->set("Hello", data2);
	cache->print_cache();
	UserData * ptr = cache->get("BYE");
	if(ptr != nullptr)
		cout<<"BYE is in the cache"<<endl;
	cache->print_cache();
}

void thread_test2(LRUCache * cache){
	UserData data, data2;
    data.SignUpId = "jigrer";
    data.password = "gregrweher";
    data.fname = "htrhre";
    data.lname = "herhtedg";
    data.num_accounts=0;
    data2.SignUpId = "ehtrrtee";
    data2.password = "htrhvd";
    data2.fname = "lsmafnlwe";
    data2.lname = "pongerewg";
    data2.num_accounts = 0;
    for(int i=0; i< MAX_NUM_ACCOUNTS; ++i){
        Account acc;
        acc.money =-1;
        acc.accountid = i;
        if(i<3)
            acc.accType = "Checking";
        else
            acc.accType = "Saving";
        data.accounts[i] = acc;
        data2.accounts[i] = acc;
    }
	cache->set("WHATUP", data);
	cache->print_cache();
	cache->set("POPPER",data2);
	cache->print_cache();
	UserData * ptr = cache->get("POPPER");
	if(ptr != nullptr)
		cout<<"POPPER is in the cache"<<endl;
	cache->print_cache();
}

int main(){
	LRUCache cache(15);
	UserData dataArr[40];
	tester(dataArr);
	for(int i=0; i<15; ++i){
		cache.set(dataArr[i*2].SignUpId, dataArr[i*2]);
	}
	cache.print_cache();
	UserData * dataptr = cache.get(dataArr[4].SignUpId);
	cout<<"GOT FROM CACHE GET "<<dataptr->SignUpId<<"  "<<dataptr->fname<< "    "<<dataptr->accounts[0].accType <<endl;
	cout<<endl;
	cache.print_cache();
	
	for(int i=1; i<=9; i+=2){
		cache.set(dataArr[i].SignUpId, dataArr[i]);
	}
	cout<<endl;
	cache.print_cache();
	cout<<endl;
	get_exception_test();
	if(cache.in_cache("EEEEEEEEEE") == true)
		cout<<"true"<<endl;
	if(cache.in_cache("ERERERERER") == false)
		cout<<"false"<<endl;
	thread t1(thread_test1, &cache);
	thread t2(thread_test2, &cache);
	t1.join();
	t2.join();
	cout<<endl;
	return 0;
	
}

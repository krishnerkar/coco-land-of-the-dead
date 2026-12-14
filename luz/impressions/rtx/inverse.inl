static float radicalInverse(U n,int base){
    float inv=1.f/base,weight=inv,sum=0;while(n){sum+=weight*(n%base);n/=base;weight*=inv;}return sum;
}

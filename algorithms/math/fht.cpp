/**
 * Nombre: FHT / Walsh-Hadamard (convolucion XOR/AND/OR)
 * Descripcion: Transformada de Hadamard rapida para convoluciones sobre
 *   subconjuntos: como multiplicar polinomios pero XOR-eando los exponentes
 *   (descomentar las lineas para AND u OR).
 * Tiempo: O(n log n)
 * Uso: vi c = multiply(p1, p2);
 */
void fht(ll* p, int n, bool inv){
    for(int l=1;2*l<=n;l*=2)for(int i=0;i<n;i+=2*l)forn(j,l){
        ll u=p[i+j],v=p[i+l+j];
        if(!inv)p[i+j]=u+v,p[i+l+j]=u-v; // XOR
        else p[i+j]=(u+v)/2,p[i+l+j]=(u-v)/2;
        //if(!inv)p[i+j]=v,p[i+l+j]=u+v; // AND
        //else p[i+j]=-u+v,p[i+l+j]=u;
        //if(!inv)p[i+j]=u+v,p[i+l+j]=u; // OR
        //else p[i+j]=v,p[i+l+j]=u-v;
    }
}
// like polynomial multiplication, but XORing exponents
// instead of adding them (also ANDing, ORing)
vi multiply(vi &p1, vi &p2){
    int n=1<<(32-__builtin_clz(max(SZ(p1),SZ(p2))-1));
    vi c1(n),c2(n);
    forn(i,SZ(p1))c1[i]=p1[i];
    forn(i,SZ(p2))c2[i]=p2[i];
    fht(c1.data(),n,false);fht(c2.data(),n,false);
    forn(i,n)c1[i]*=c2[i];
    fht(c1.data(),n,true);
    return c1;
}
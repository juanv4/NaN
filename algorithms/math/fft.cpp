/**
 * Nombre: FFT (multiplicacion de polinomios)
 * Descripcion: Transformada rapida de Fourier iterativa para multiplicar dos
 *   polinomios (o enteros grandes). multiply devuelve los coeficientes del
 *   producto. Usa long double para ganar precision con coeficientes grandes.
 * Tiempo: O(n log n)
 * Uso: vector<tipo> c = multiply(p1, p2);
 */
typedef long long tipo;
typedef long double ld; 

struct CD{
    ld r,i;
    CD(ld r=0,ld i=0):r(r),i(i){}
    ld real()const{return r;}
    void operator /=(const tipo c){r/=c; i/=c;}
};
CD operator*(const CD& a, const CD& b){return CD(a.r*b.r-a.i*b.i,a.r*b.i+a.i*b.r);}
CD operator+(const CD& a, const CD& b){return CD(a.r+b.r,a.i+b.i);}
CD operator-(const CD& a, const CD& b){return CD(a.r-b.r,a.i-b.i);}
const ld pi=acos(-1);
vector<CD> cp1,cp2;
vector<tipo> R;

void dft(CD* a, tipo n, bool inv){
    forn(i, n) if(R[i]<i) swap(a[R[i]],a[i]);
    for(int m=2;m<=n;m*=2){
        ld z=2*pi/m*(inv?-1:1);
        CD wi=CD(cos(z),sin(z));
        for(int j=0;j<n;j+=m){
            CD w(1);
            for(int k=j,k2=j+m/2;k2<j+m;k++,k2++){
                CD u=a[k]; CD v=a[k2]*w;a[k]=u+v;a[k2]=u-v;w=w*wi;
            }
        }
    }
    if(inv) forn(i,n) a[i]/=n;
}

vector<tipo> multiply(vector<tipo> &p1, vector<tipo> &p2){
    tipo n=SZ(p1)+SZ(p2)+1;
    tipo m=1,cnt=0;
    while(m<=n) m+=m,cnt++;
    R.resize(m);
    forn(i, m){R[i]=0;forr(j,0,cnt)R[i]=(R[i]<<1)|((i>>j)&1);}
    cp1.assign(m,CD()); cp2.assign(m,CD());
    forn(i, SZ(p1)) cp1[i]=p1[i];
    forn(i, SZ(p2)) cp2[i]=p2[i];
    dft(cp1.data(),m,0); dft(cp2.data(),m,0);
    forn(i, m) cp1[i]=cp1[i]*cp2[i];
    dft(cp1.data(),m,1);
    vector<tipo> res;
    n -= 2;
    forn(i,n) res.pb((ll)floor(cp1[i].real()+.5));
    return res;
}

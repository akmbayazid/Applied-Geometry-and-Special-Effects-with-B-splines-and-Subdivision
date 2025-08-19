#ifndef GM_PARAMETRICS_CURVES_BlendingSplineCurve_H
#define GM_PARAMETRICS_CURVES_BlendingSplineCurve_H

//#include<QtWidgets>
#include "parametrics/curves/gmpcircle.h"
#include "parametrics/curves/gmpsubcurve.h"
#include "parametrics/gmpcurve.h"


namespace GMlib {


template <typename T>
class MyBlendingSplineCurve : public PCurve<T,3> {
    GM_SCENEOBJECT(MyBlendingSplineCurve)
    public:
        MyBlendingSplineCurve( PCurve <T ,3 >* model_curve, int n);
    MyBlendingSplineCurve( const MyBlendingSplineCurve<T>& copy );
    virtual ~MyBlendingSplineCurve();

    //****************************************
    //****** Virtual public functions   ******
    //****************************************

    // from PCurve
    bool                isClosed() const override;

protected:
    // Virtual functions from PCurve, which have to be implemented locally
    void                eval(T t, int d, bool l) const override;
    T                   getStartP() const override;
    T                   getEndP()   const override;

    // Protected data for the curve
    int                   _d;
    int                   _n;
    int                   _k;
    double                time;
    bool increase;
    std::vector<T>        _t;
    //    DVector<Vector<T,3>>  _c;
    std::vector<Vector<float,3>>   moveVector;
    PCurve <T ,3 >*          _modelCurve ;
    DVector<PCurve <T ,3 >*> _c; // local curves


    void        makeKnotsOpen(int n,  T s, T e);
    void        makeKnotsClosed(int n, T s, T e);
    void        findControlPoints( const DVector<Vector<T,3>>& p,int m, int n);

    void        localSimulate(double dt) override;

    int         findI(T t) const;
    T           getW(int d, int i, T t) const;
    Vector<T,2> getB(int i, T t) const;

    T           getBlend(T t) const;
    void        localcurves(int n, bool closed) ;


}; // END class MyB-spline


// Include MyB-spline class function implementations
//*****************************************
// Constructors and destructor           **
//*****************************************


template <typename T>
inline
MyBlendingSplineCurve<T>::MyBlendingSplineCurve(PCurve <T ,3 >* model_curve, int n):PCurve<T,3>(20, 0, 0), _d(1), _k(2) {

    _modelCurve = model_curve;
    _n=n;
    time =0;
    increase = true;

    if(isClosed())
    {
        _c.setDim(n+1);
        makeKnotsClosed(n, _modelCurve->getParStart(),_modelCurve->getParEnd());
        for(int i=0;i<n; i++)
        {
            _c[i]= new PSubCurve<T>(_modelCurve,_t[i],_t[i+2],_t[i+1]);
            _c[i]->toggleDefaultVisualizer();
            _c[i]->sample(10,0);
            this->insert(_c[i]);
            _c[i]->setCollapsed(true);
        }
        _c[n]=_c[0];
    }
    else
    {
        _c.setDim(n);
        makeKnotsOpen(n, _modelCurve->getParStart(),_modelCurve->getParEnd());
        for(int i=0;i<n; i++)
        {
            _c[i]= new PSubCurve<T>(_modelCurve,_t[i],_t[i+2],_t[i+1]);
            _c[i]->toggleDefaultVisualizer();
            _c[i]->sample(10,0);
            this->insert(_c[i]);
            _c[i]->setCollapsed(true);
        }

    }

}

template <typename T>
inline
MyBlendingSplineCurve<T>::MyBlendingSplineCurve( const MyBlendingSplineCurve<T>& copy ) : PCurve<T,3>(copy) {
    _d = copy._d;
    _k = copy._k;
    _t = copy._t;
    _c = copy._c;
}



/*! MyB-spline<T>::~MyB-spline()
   *  The destructor
   *  clean up and destroy all private data
   */
template <typename T>
MyBlendingSplineCurve<T>::~MyBlendingSplineCurve() {}


//***************************************************
// Overrided (public) virtual functons from PCurve **
//***************************************************

/*! bool MyB-spline<T>::isClosed() const
   *  To tell that this curve (line) is always open.
   *
   */
template <typename T>
bool MyBlendingSplineCurve<T>::isClosed() const {
    return _modelCurve->isClosed();
}



//******************************************************
// Overrided (protected) virtual functons from PCurve **
//******************************************************


template <typename T>
T MyBlendingSplineCurve<T>::getBlend(T t)const{
    //return 3*t*t - 2*t*t*t;
    return t*t / (t*t +(1-t*t));
}

template <typename T>
void MyBlendingSplineCurve<T>::localSimulate( double dt ) {
    static int count = 0 ;
    static double in  = 0.2;
    int x = 10;
    //double time=0;
    DVector<PCurve <T ,3 >*> left;
    DVector<PCurve <T ,3 >*> right;
    if(count == 300)
    {
        in = -in;

        int scale =  count/10;
        count = 0;

        GMlib::Color scarlet = scale * GMlib::GMcolor::blue() + (1 - scale) * GMlib::GMcolor::forestGreen();
        this->setColor(scarlet);
        //        this->rotateParent(dt, Vector<float,3>(0,1,0));
    }
//    for(int i=0; i<_n; i++){
//        int tmp = i/2;
//        right.push_back(_c[tmp]);
//    }
//    for(int i=0; i<_n; i++){
//        int tmp = _n/2+(i/2);
//        left.push_back(_c[tmp]);
//    }

//    std::cout<<time<<std::endl;

//    if ( time >= 3){
//        increase = false;
//    }
//    else if(time <=-3){
//        increase = true;
//    }

//    if (increase){
//        time+= dt;
//        for(int i=0; i<right.getDim()-1; i++){
//            right[i]->translateParent(dt*in* cos(x), true);
//            right[i]->rotateParent(dt, Vector<float,3>(0,1,0));
//        }
//    }
//    else {
//        time-= dt;


//    for(int i=0; i<left.getDim()-1; i++){
//        left[i]->translateParent(dt*in* cos(x), true);
//        left[i]->rotateParent(dt, Vector<float,3>(0,1,0));
//    }
//    }

    if(_modelCurve) {
        std::vector<Vector<T,3>> v;
        for(int i=0; i<_n; i++){
            v.push_back(UnitVector<T, 3>(i, _n-i , i-5)); //generates the path for translate
        }
                  for(int i=0; i<_n; i++){
                     // int tmp = i/2;
                      //_c[i]->rotateParent(dt, Vector<float,3>(0,1,0));
                    //  _c[i]->translateParent(dt*in*v[i], true);
                      //_c[i]->translateParent(dt*in* v[i], true);
                    //  _c[i]->turn(30,true);
                     // _c[tmp] -> rotate(dt, v[i]);


         }
        this->setEditDone(true);
        PCurve<T,3>::sample(70,0);
        count++;
    }

}
template <typename T>
void MyBlendingSplineCurve<T>::localcurves(int n, bool closed){
    for( int i=0; i<n; i++){
        PSubCurve<T>* ps = new PSubCurve<T>(_modelCurve, _t[i],_t[i+2],_t[i+1]);
        _c[i]=ps;
        ps->toggleDefaultVisualizer();
        ps->sample(10,0);
        this->insert(ps);
        ps->setCollapsed(true);
    }
    _c[0]->rotateParent(30,Vector<float,3>(1,0,0));
    if (_modelCurve->isClosed()){
        _c[n]=_c[0];
    }
}

template <typename T>
void MyBlendingSplineCurve<T>::findControlPoints( const DVector<Vector<T,3>>& p, int m, int n )  {
    T dt =  getParDelta()/(m-1);
    DMatrix<T>A(m,n,T(0));

    for(int j=0;j<m;j++)
    {
        T t = getParStart()+ j * dt;
        int i = findI(t);
        Vector<T,2> b= getB(i,t);
        A[j][i-2] = b[0];
        A[j][i-1] = b[1];
        A[j][i] = b[2];
    }

    DMatrix<T>AT = A;
    AT.transpose();
    DMatrix<T> B = AT * A;
    DVector<Vector<T,3>> q = AT * p;
    B.invert();
    _c = B * q;

}


template <typename T>
void MyBlendingSplineCurve<T>::eval( T t, int d, bool /*l*/ ) const {

    this->_p.setDim( d + 1 );

    int i = findI(t);
   // std::cout<<i<< " now print "<<t<<std::endl;
    Vector<T,2> b = getB(i, t);
    //  std::cout<<t<<std::endl;
    DVector<Vector<T,3>> c1=_c[i-1]->evaluateParent(t, 0);
    DVector<Vector<T,3>> c2=_c[i]->evaluateParent(t, 0);

    this->_p[0] = b[0]*c1[0] + b[1]*c2[0] ;

}




// Protected help functions


template <typename T>
void MyBlendingSplineCurve<T>::makeKnotsOpen(int n, T s, T e) {

    _t.resize( n + _k );

    //  std::cout<<_k<<std::endl;
    for(int i=0 ; i < _d; i++ )              // Set the start knots
        _t[i] = s;
    T dt = (e-s)/n-1 ;
    for( int i = _k; i < n; i++ )  // Set the ""-knots
        _t[i] = s + (i-1)*dt;
    for(int i= n; i < _d; i++ )     // Set the end knots
        _t[i] = e;


    //std::cout<<_t<<std::endl;

}

// Protected help functions


template <typename T>
void MyBlendingSplineCurve<T>::makeKnotsClosed(int n, T s, T e) {

    _t.resize(n  + _k);
    T dt = (e-s)/n;

    for(int i = 0; i < n+_k; i++ )
        _t[i] = s+(i-1)*dt;

    std::cout<<_t<<std::endl;

}


template <typename T>
int MyBlendingSplineCurve<T>::findI(T t) const{
    for(int i =_d; i<_c.getDim(); i++)
        if(t>=_t[i] && t < _t[i+1])
            return i;
    return _c.getDim()-1;
}

template <typename T>
T MyBlendingSplineCurve<T>::getW(int d, int i, T t) const{

    return (t-_t[i])/(_t[i+d]-_t[i]);
}


template <typename T>
Vector<T,2> MyBlendingSplineCurve<T>::getB(int i, T t) const{

    T w1i = getBlend(getW(1,i,t));

    Vector<T,2> b;
    b[0] = (1-w1i);
    b[1] = w1i;

    return b;
}


template <typename T>
T MyBlendingSplineCurve<T>::getStartP() const {
    return _t[_d];
}



template <typename T>
T MyBlendingSplineCurve<T>::getEndP() const {
    return _t[_c.getDim()];
}

} // END namepace GMlib


#endif // GM_PARAMETRICS_CURVES_MyB-spline_H

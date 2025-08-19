#ifndef GM_PARAMETRICS_CURVES_MyB_spline_H
#define GM_PARAMETRICS_CURVES_MyB_spline_H


#include "parametrics/gmpcurve.h"
#include "gmdmatrix.h"




namespace GMlib {


  template <typename T>
  class MyB_spline : public PCurve<T,3> {
    GM_SCENEOBJECT(MyB_spline)
  public:
    MyB_spline( const DVector<Vector<T,3>>& c);
    MyB_spline( const DVector<Vector<T,3>>& p, int n);
    MyB_spline( const MyB_spline<T>& copy );
    virtual ~MyB_spline();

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
    int                   _k;
    std::vector<T>        _t;
    DVector<Vector<T,3>>  _c;

    void        makeKnots(int n, int k);
    int         findI(T t) const;
    T           getW(int d, int i, T t) const;
    Vector<T,3> getB(int i, T t) const;

  }; // END class MyB-spline


// Include MyB-spline class function implementations
//*****************************************
// Constructors and destructor           **
//*****************************************


  template <typename T>
  inline
  MyB_spline<T>::MyB_spline(const DVector<Vector<T,3>>& c):PCurve<T,3>(20, 0, 0), _d(2), _k(3) {

    _c = c;
    makeKnots(c.getDim(), _k);
  }



  template <typename T>
  inline
  MyB_spline<T>::MyB_spline(const DVector<Vector<T,3>>& p, int n):PCurve<T,3>(20, 0, 0), _d(2), _k(3) {


      _c.setDim(n);
      makeKnots(n, _k);

    // Find controll points


    int m= p.getDim();
    DMatrix<T>A(m,n,T(0));
    for(int j=0;j<m;j++){
        T t = getParStart()+j*getParDelta()/(m-1);
        int i = findI(t);

        GMlib::Vector<T,3>  b=getB(i,t);
        A[j][i-2]= b[0];
        A[j][i-1]= b[1];
        A[j][i]= b[2];
    }

    GMlib::DMatrix<T>  AT=A;
    AT.transpose();
    GMlib::DMatrix<T> B = AT*A;
    GMlib::DVector<Vector<T,3>> q = AT*p;
    B.invert();
    _c=B*q;


  }



  template <typename T>
  inline
  MyB_spline<T>::MyB_spline( const MyB_spline<T>& copy ) : PCurve<T,3>(copy) {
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
  MyB_spline<T>::~MyB_spline() {}




  //***************************************************
  // Overrided (public) virtual functons from PCurve **
  //***************************************************

  /*! bool MyB-spline<T>::isClosed() const
   *  To tell that this curve (line) is always open.
   *
   */
  template <typename T>
  bool MyB_spline<T>::isClosed() const {
    return false;
  }



  //******************************************************
  // Overrided (protected) virtual functons from PCurve **
  //******************************************************


  template <typename T>
  void MyB_spline<T>::eval( T t, int d, bool /*l*/ ) const {

    this->_p.setDim( d + 1 );

    int i = findI(t);
    Vector<T,3> b = getB(i, t);

    this->_p[0] = b[0]*_c[i-2] + b[1]*_c[i-1] + b[2]*_c[i];

//    if( this->_dm == GM_DERIVATION_EXPLICIT ) {
//      if( d )     this->_p[1] = _v;
//    }
  }




  template <typename T>
  T MyB_spline<T>::getStartP() const {
    return _t[_d];
  }



  template <typename T>
  T MyB_spline<T>::getEndP() const {
    return _t[_c.getDim()];
  }



  // Protected help functions


  template <typename T>
  void MyB_spline<T>::makeKnots(int n, int k) {
    for(int i=0; i<_k; i++)
      _t.push_back(0);
    for(int i=_k; i<_c.getDim(); i++)
      _t.push_back(i-_d);
    for(int i=0; i<_k; i++)
      _t.push_back(_t[_c.getDim()-1]+1);
  }


  template <typename T>
  int MyB_spline<T>::findI(T t) const{
    for(int i =_d; i<_c.getDim(); i++)
      if(t>=_t[i] && t < _t[i+1])
        return i;
    return _c.getDim()-1;
  }

  template <typename T>
  T MyB_spline<T>::getW(int d, int i, T t) const{

    return (t-_t[i])/(_t[i+d]-_t[i]);
  }


  template <typename T>
  Vector<T,3> MyB_spline<T>::getB(int i, T t) const{

    T w1i = getW(1,i,t);
    T w2im1 = getW(2,i-1,t);
    T w2i = getW(2,i,t);
    Vector<T,3> b;
    b[0] = (1-w1i)*(1-w2im1);
    b[1] = (1-w1i)*w2im1 + w1i*(1-w2i);
    b[2] = w1i*w2i;
    return b;
  }

} // END namepace GMlib


#endif // GM_PARAMETRICS_CURVES_MyB-spline_H

#ifndef BLENDING_CURVE_H
#define BLENDING_CURVE_H
#include <parametrics/gmpcurve.h>
#include <parametrics/curves/gmpsubcurve.h>
namespace GMlib {
  template <typename T>
  class Blending_curve : public PCurve<T,3> {
    GM_SCENEOBJECT(Blending_curve)
  public:
    Blending_curve( PCurve<T,3>* c, int n);        // SUB_CURVE type constructor
    Blending_curve( const Blending_curve<T>& copy );
    virtual ~Blending_curve(){}
    bool                   isClosed() const override;
  protected:
    PCurve<T,3>*                 _modelcurve;
    DVector<PCurve<T,3>*>        _c;          //!< Local curves (control curves)
    std::vector<T>               _t;          //!< knot vector
    int                          _d;
    int                          _k;

    // Virtual functions from PCurve, which have to be implemented locally
    void                   eval( T t, int d, bool l) const override;
    T                      getEndP()   const override;
    T                      getStartP() const override;

    // Local help functions
    Vector<T,2>           getB(int i, T t) const;
    void                  knotvectoropen(int n, int k);
    void                  knotvectorclosed(int n, int k);
    T                     getBfunc(T t) const;
    T                     getW(int d, int i, T t) const;
    int                   findi(T t) const;
    void                  localcurves(int n, bool closed);
    void                  localSimulate(double dt);
    //void                   init(bool closed);
  }; // END class MyBSBlending_curve





  template <typename T>
  inline
  Blending_curve<T>::Blending_curve( PCurve<T,3>* c, int n): PCurve<T,3>(20, 0, 0), _d(1), _k(2){
    _modelcurve= c;
      if (c->isClosed()) {
        _c.setDim(n+1);
        knotvectorclosed(n+1, _k);
      } else{
        _c.setDim(n);
         knotvectoropen(n, _k);
      }
    localcurves(n, c->isClosed());
  }


  template <typename T>
  inline
  Blending_curve<T>::Blending_curve( const Blending_curve<T>& copy ) : PCurve<T,3>(copy) {
      _d= copy._d;
      _k= copy._k;
      _t= copy._t;
      _c= copy._c;
  }


  template <typename T>
  bool Blending_curve<T>::isClosed() const {
    return _modelcurve->isClosed();
  }


  template <typename T>
  void Blending_curve<T>::eval( T t, int d, bool /*l*/ ) const {
    this->_p.setDim( d + 1 );
    int i = findi(t);
    Vector<T,2> b = getB(i, t);
    DVector<Vector<T,3>> c1 = _c[i-1]->evaluateParent(t,d);
    DVector<Vector<T,3>> c2 = _c[i]->evaluateParent(t,d);
    this->_p = b[0]*c1 + b[1]*c2;
   // std::cout<< i << " " <<c1 << std::endl;
  }
  /*! T Blending_curve<T>::getStartP() const
   *  Provides the start parameter value associated with
   *  the eval() function implemented above.
   *  (the start parameter value = 0).
   *
   *  \return The parametervalue at start of the internal domain
   */


  template <typename T>
  T Blending_curve<T>::getStartP() const {
    return _t[_d];
  }


  template <typename T>
  T Blending_curve<T>::getEndP() const {
    return _t[_c.getDim()];
  }


  template <typename T>
  void Blending_curve<T>::knotvectoropen(int n, int k) {
      T st=_modelcurve->getParStart();
      T dt=_modelcurve->getParDelta()/(n-1);
      T et=_modelcurve->getParEnd();
      for(int i=0; i<_k; i++)
          _t.push_back(st);
      for(int i=_k; i<_c.getDim(); i++)
          _t.push_back(st+(i-1)*dt);
      for(int i=0; i<_k; i++)
          _t.push_back(et);
  }


  template <typename T>
  void Blending_curve<T>::knotvectorclosed(int n, int k) {
      T st=_modelcurve->getParStart();
      T dt=_modelcurve->getParDelta()/(n);
      T et=_modelcurve->getParEnd();
      for(int i=0; i<_k; i++)
          _t.push_back(st);
      for(int i=_k; i<_c.getDim(); i++)
          _t.push_back(st+(i-1)*dt);
      for(int i=0; i<_k; i++)
          _t.push_back(et);
      _t[0]=_t[1]-dt;
      _t[n+1]=_t[n]+dt;
  }


   template <typename T>
   Vector<T,2> Blending_curve<T>::getB(int i, T t) const{
          T w1i = getW(1,i,t);
          Vector<T,2> b;
          b[0] = (1-w1i);
          b[1] = w1i;
          return b;
  }


   template <typename T>
   T Blending_curve<T>::getBfunc(T t) const{
       return t-(1/(2*M_PI))*sin(2*M_PI*t);
   }


   template <typename T>
   T Blending_curve<T>::getW(int d, int i, T t) const{
       T w=(t-_t[i])/(_t[i+d]-_t[i]);
       return getBfunc(w);
   }


   template <typename T>
   int Blending_curve<T>::findi(T t) const {
     for(int i=_d; i<_c.getDim(); i++)
        if(t>=_t[i] && t<_t[i+1])
           return i;
     return _c.getDim()-1;
 }

   template <typename T>
   void Blending_curve<T>::localcurves(int n, bool closed){
       for( int i=0; i<n; i++){
           PSubCurve<T>* ps = new PSubCurve<T>(_modelcurve, _t[i],_t[i+2],_t[i+1]);
           _c[i]=ps;
           ps->toggleDefaultVisualizer();
           ps->sample(10,0);
           this->insert(ps);
           ps->setCollapsed(true);
       }

       if (_modelcurve->isClosed()){
           _c[n]=_c[0];
       }
   }


   template <typename T>
   void Blending_curve<T>::localSimulate(double dt){





//       if(_modelcurve) {
//           int _n=0;

//        int n=isClosed()?_c.getDim()-1:_c.getDim();
//
//       for (int j=0;j<_n;j++){
//           v.push_back(UnitVector<T,3>(6,_n-j,1-j));
//       }
//       for (int i=0;i<_n;i++){
//           _c[i]->rotateParent(dt,Vector<T,3>(0,1,0));
//           _c[i]->translateParent(dt*_in*v[i],true);

//       }
       static int count = 0;
       static double _in = 0.3;
       if(count == 500){

           _in = -_in;
           count =0;
       }
       if(_modelcurve){
           std::vector<Vector<T,3>>v;
           int n=isClosed()?_c.getDim()-1:_c.getDim();
           for (int j=0;j<n;j++){
               v.push_back(UnitVector<T,3>(-j,n-j,1-j));
           }
           for(int i=0; i<n; i++){
               _c[i]->rotateParent(dt, Vector<T,3>(0,1,0));
               _c[i]->translateParent(dt*_in*v[i],true);
           }
           this->setEditDone(true);
           PCurve<T,3>::sample(40,0);
           count ++;
       }



   }
 } // END namepace GMlib
#endif // BLENDING_CURVE_H

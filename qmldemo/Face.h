#ifndef Face_H
#define Face_H


#include "parametrics/gmpcurve.h"
#include "scene/gmsceneobject.h"
namespace GMlib {


template <typename T>
class Face_New : public PCurve<T,3> {
    GM_SCENEOBJECT(Face_New);

public:
    Face_New(  T Ky = 3, T Kx = 4 , T a = 2, T b = 3 );
    Face_New( const Face_New<T>& copy );
    virtual ~Face_New();


    //****************************************
    //****** Virtual public functions   ******
    //****************************************

    // from PCurve
    bool            isClosed() const ;

protected:
    // Virtual functions from PCurve, which have to be implemented locally
    void            eval(T t, int d,  bool l) const override;
    T               getStartP() const override;
    T               getEndP()   const override;

    T a, b,c, Kx, Ky;


}; // END class Face_New

} // END namepace GMlib

// Include Face_New class function implementations

//*****************************************
// Constructors and destructor           **
//*****************************************

/*! Face_New<T>::Face_New( T radius )
 *  Default constructor, to make a circle with the radius = radius.
 *
 *  \param[in] radius      (default 20) The radius of the circle
 */
template <typename T>
inline
GMlib::Face_New<T>::Face_New(  T Kx, T Ky, T a, T b) : PCurve<T,3>(20, 0, 7) {
    // Note that the last parameter in the PCurve constructor is 7,
    // this because 7 derivatives in eval() is implemented!!!!
    this->Kx = Kx;
    this->Ky = Ky;
    this->a = a;
    this->b = b;
    this->c=c;


}


/*! Face_New<T>::Face_New(const Face_New<T>& copy )
   *  A copy constructor
   *  Making a copy of the curve (circle)
   *
   *  \param[in] copy The curve to copy
   */
template <typename T>
inline
GMlib::Face_New<T>::Face_New( const Face_New<T>& copy ) : PCurve<T,3>(copy) {}



/*! Face_New<T>::~Face_New()
   *  The destructor
   *  clean up and destroy all private data
   */
template <typename T>
GMlib::Face_New<T>::~Face_New() {}








//***************************************************
// Overrided (public) virtual functons from PCurve **
//***************************************************

/*! bool Face_New<T>::isClosed() const
   *  To tell that this curve (circle) is closed.
   */
template <typename T>
bool GMlib::Face_New<T>::isClosed() const {
    return true;
}



//******************************************************
// Overrided (protected) virtual functons from PCurve **
//******************************************************

/*! void Face_New<T>::eval( T t, int d, bool l ) const
   *  Evaluation of the curve at a given parameter value
   *  To compute position and d derivatives at parameter value t on the curve.
   *  7 derivatives are implemented
   *
   *  \param  t[in]  The parameter value to evaluate at
   *  \param  d[in]  The number of derivatives to compute
   *  \param  l[in]  (dummy) because left and right are always equal
   */
template <typename T>
void GMlib::Face_New<T>::eval( T t, int d, bool /*l*/ ) const {

    this->_p.setDim( d + 1 );


    int x =1;


    //    x = a* cos(kx * t);
    //    y = a* sin (ky * t)/2;


    // Fish

    //    this->_p[0][0] = a * cos(t) - (a * pow(sin(t),2))/sqrt(2);
    //    this->_p[0][1] = a *  cos(t) * sin( t);
    //    this->_p[0][2] = T(0);

    //Diamond Shape

    //    this->_p[0][0] = a * pow(sin(t),3) ;
    //    this->_p[0][1] = b *  pow(cos(t),3);
    //    this->_p[0][2] = T(0);

    //petals
//    this->_p[0][0] = a * cos(b*t)*cos(t) ;
//    this->_p[0][1] = a *  cos(b*t)*sin(t);
//    this->_p[0][2] = T(0);
//    this->_p[0][0] = 3 * cos(t)-cos(3*t) ;
//    this->_p[0][1] = 3 *  sin(t)*sin(3*t)*a;
//    this->_p[0][2] = T(0);

        this->_p[0][0] = sin(t)*(exp(cos(t))-2.0*cos(4.0*t)- pow(sin(t/12.0),5));
        this->_p[0][1] = cos(t)*(exp(cos(t))-2.0*cos(4.0*t)-pow(sin(t/12.0),5));
        this->_p[0][2] = T(0);


    //   this->_p[0][2] = T(0);


}



/*! T Face_New<T>::getStartP() const
   *  Provides the start parameter value associated with
   *  the eval() function implemented above.
   *  (the start parameter value = 0).
   *
   *  \return The parametervalue at start of the internal domain
   */
template <typename T>
T GMlib::Face_New<T>::getStartP() const {
    return T(0);
}



/*! T Face_New<T>::getEndP() const
   *  Provides the end parameter value associated with
   *  the eval() function implemented above.
   *  (the end parameter value = 2*Pi).
   *
   *  \return The parametervalue at end of the internal domain
   */
template <typename T>
T GMlib::Face_New<T>::getEndP()const {
    return T(    M_2PI );
}






#endif // TEST_H

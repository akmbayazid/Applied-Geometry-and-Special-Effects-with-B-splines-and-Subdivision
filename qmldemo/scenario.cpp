
#include <iostream>
#include "scenario.h"
//#include "testtorus.h"
#include "myB-spline.h"
//#include "gmdmatrix.h"
#include "scene/gmsceneobject.h"
#include "BlendingSurface.h"
#include "parametrics/surfaces/gmpplane.h"
#include "SubDevision.h"
#include "Blending_curve.h"
#include "parametrics/surfaces/gmptorus.h"
#include "parametrics/surfaces/gmpcylinder.h"
#include "test_new.h"
#include "myBlendingSplineCurve.h"
#include "Face.h"
//#include "BlendingSplineCurve.h"



// hidmanager
//#include "hidmanager/defaulthidmanager.h"

// gmlib
#include <scene/light/gmpointlight.h>
#include <scene/sceneobjects/gmpathtrack.h>
#include <scene/sceneobjects/gmpathtrackarrows.h>
#include "parametrics/curves/gmpline.h"
#include "parametrics/curves/gmpcircle.h"
#include "parametrics/gmpcurve.h"

// qt
#include <QQuickItem>


template <typename T>
inline
std::ostream& operator<<(std::ostream& out, const std::vector<T>& v) {
  out << v.size() << std::endl;
  for(int i=0; i<v.size(); i++) out << " " << v[i];
  out << std::endl;
  return out;
}




void Scenario::initializeScenario() {

  // Insert a light
  GMlib::Point<GLfloat,3> init_light_pos( 2.0, 4.0, 10 );
  GMlib::PointLight *light = new GMlib::PointLight(  GMlib::GMcolor::white(), GMlib::GMcolor::white(),
                                                     GMlib::GMcolor::white(), init_light_pos );
  light->setAttenuation(0.8f, 0.002f, 0.0008f);
  this->scene()->insertLight( light, false );

  // Insert Sun
  this->scene()->insertSun();

  // Default camera parameters
  int init_viewport_size = 600;
  GMlib::Point<float,3>  init_cam_pos( 0.0f, 0.0f, 0.0f );
  GMlib::Vector<float,3> init_cam_dir( 0.0f, 1.0f, 0.0f );
  GMlib::Vector<float,3> init_cam_up(  1.0f, 0.0f, 0.0f );

  // Projection cam
  auto proj_rcpair = createRCPair("Projection");
  proj_rcpair.camera->set(init_cam_pos,init_cam_dir,init_cam_up);
  proj_rcpair.camera->setCuttingPlanes( 1.0f, 8000.0f );
  proj_rcpair.camera->rotateGlobal( GMlib::Angle(-45), GMlib::Vector<float,3>( 1.0f, 0.0f, 0.0f ) );
  proj_rcpair.camera->translateGlobal( GMlib::Vector<float,3>( 0.0f, -20.0f, 20.0f ) );
  scene()->insertCamera( proj_rcpair.camera.get() );
  proj_rcpair.renderer->reshape( GMlib::Vector<int,2>(init_viewport_size, init_viewport_size) );


  /***************************************************************************
   *                                                                         *
   * Standar example, including path track and path track arrows             *
   *                                                                         *
   ***************************************************************************/

  //B_Spline

//  GMlib::DVector<GMlib::Vector<float,3>> c_points(10);
//  c_points[0]= GMlib::Vector<float,3>(1,1,0);
//  c_points[1]= GMlib::Vector<float,3>(1,2,0);
//  c_points[2]= GMlib::Vector<float,3>(1,3,0);
//  c_points[3]= GMlib::Vector<float,3>(2,1,0);
//  c_points[4]= GMlib::Vector<float,3>(2,2,0);
//  c_points[5]= GMlib::Vector<float,3>(2,3,0);
//  c_points[6]= GMlib::Vector<float,3>(3,2,0);
//  c_points[7]= GMlib::Vector<float,3>(3,4,0);
//  c_points[8]= GMlib::Vector<float,3>(3,5,0);
//  c_points[9]= GMlib::Vector<float,3>(1,5,0);

//  auto mybspl = new GMlib::MyB_spline<float>(c_points);
//  mybspl-> toggleDefaultVisualizer();
//  mybspl-> sample(60,0);
//  this->scene()-> insert(mybspl);
//  mybspl->setLineWidth(3);
//  for (int i = 0;i<9; i++)
//  {
//      auto line = new GMlib::PLine<float>(GMlib::Point<float,3>(c_points[i]),GMlib::Point<float,3>(c_points[i+1]));
//      line-> toggleDefaultVisualizer();
//      line->setColor(GMlib::GMcolor::blue());
//      line-> sample(4,0);
//      this->scene()-> insert(line);
// }

//  auto mybspl_2 = new GMlib::MyB_spline<float>(c_points,8);

//  mybspl_2-> toggleDefaultVisualizer();
//  mybspl_2->setColor(GMlib::GMcolor::cyan());
//  mybspl_2-> sample(60,0);
//  this->scene()-> insert(mybspl_2);
//  mybspl_2->setLineWidth(5);

//------------------------------------------------------------

  //GMlib::DVector<GMlib::Vector<float,3>> P(50);
//  int n;


// BSplineCircle

//  GMlib::DVector<GMlib::Vector<float,3>> P(50);
//  auto cir= new GMlib::PCircle<float>(10);
//  for( int i=0;i<50;i++){

//      P[i]=cir->getPosition(cir->getParStart()+i*cir->getParDelta()/49);
//  }
//  auto BSplineCircle = new GMlib::MyB_spline<float> (P,8);
//  BSplineCircle-> toggleDefaultVisualizer();
//  BSplineCircle->setColor(GMlib::GMcolor::orange());
//  BSplineCircle-> sample(80,0);
//  BSplineCircle->setLineWidth(3);
//  this->scene()-> insert(BSplineCircle);


//  GMlib::Material mm(GMlib::GMmaterial::polishedBronze());
//  mm.set(45.0);

//  auto ptom = new TestTorus(1.0f, 0.4f, 0.6f);
//  ptom->toggleDefaultVisualizer();
//  ptom->sample(60,60,1,1);
//  this->scene()->insert(ptom);
//  auto ptrack = new GMlib::PathTrack();
//  ptrack->setLineWidth(2);
//  ptom->insert(ptrack);
//  auto ptrack2 = new GMlib::PathTrackArrows();
//  ptrack2->setArrowLength(2);
//  ptom->insert(ptrack2);




  // subdivision Curve

//  GMlib::DVector<GMlib::Vector<float,3>> c_points(6);
//  c_points[0] = GMlib::Vector<float,3>(0,0,0);
//  c_points[1] = GMlib::Vector<float,3>(1,1,0);
//  c_points[2] = GMlib::Vector<float,3>(1,2,0);
//  c_points[3] = GMlib::Vector<float,3>(3,2,0);
//  c_points[4] = GMlib::Vector<float,3>(4,2,0);
//  c_points[5] = GMlib::Vector<float,3>(5,2,0);

//  auto sub_div = new GMlib:: SubDivCu<float>(c_points);
//   sub_div->toggleDefaultVisualizer();
//   sub_div->sample(3,2);
//   sub_div->setLineWidth(3);
//   this->scene()-> insert(sub_div);



   //-----------------------------


  //Blending Curve


//  auto mycurve = new GMlib:: PCircle<float>(3);
//  auto bscurve = new GMlib::Blending_curve<float>(mycurve,5);

//    bscurve->toggleDefaultVisualizer();
//    bscurve->sample(80,0);
//    bscurve->setColor(GMlib::GMcolor::cyan());
//    bscurve->setLineWidth(5);
//    this->scene()->insert(bscurve);

//----------------------------------------------------------------


  //Blending sub surface


//      GMlib::Point<float, 3> MyPoint(0, 0, 0);
//      GMlib::Vector<float, 3> V1(1, 0, 0);
//      GMlib::Vector<float, 3> V2(0, 1, 0);

//      auto t_flate = new GMlib::PPlane<float>(MyPoint, V1, V2);

//      auto Blending_Spline = new GMlib::BlendingSplineSurface<float>(t_flate, 4, 3);
//      Blending_Spline->toggleDefaultVisualizer();
//      Blending_Spline->sample(40, 40, 1, 1);
//      Blending_Spline->setColor(GMlib::GMcolor::cyan());
//      this->scene()->insert(Blending_Spline);
 //--------------------------------------------------------------------------------

//       //PCylinder( T rx = 1, T ry = 2, T h = 2 );
       //PPlane( const Point<T,3>& p, const Vector<T,3>& u, const Vector<T,3>& v );

     // auto cylinder = new GMlib::PCylinder<float>();

      //auto test_flate = new GMlib::PCylinder<float>(2, 2, 4);


      //--------------------------------------------------------------------------------

      //auto torus = new GMlib::PTorus<float>();

      //auto test_flate = new GMlib::PCylinder<float>(2, 2, 4);

//      auto Blending_Spline = new GMlib::BlendingSplineSurface<float>(cylinder, 3, 3);
//      Blending_Spline->toggleDefaultVisualizer();
//      Blending_Spline->sample(40, 40, 1, 1);
//      //Blending_Spline->setColor(GMlib::GMcolor::cyan());
//      this->scene()->insert(Blending_Spline);



  // Personal Work

//    auto test_new = new GMlib::Test_New<float>(3);
//     //fish one call with Blending spline curve
//     auto bspline_new = new GMlib::MyBlendingSplineCurve<float>(test_new,6);
//     bspline_new-> toggleDefaultVisualizer();
//     bspline_new-> sample(60,0);
//     bspline_new->setColor(GMlib::GMcolor::blue());
//     this->scene()-> insert(bspline_new);
//     bspline_new->setLineWidth(5);

      auto test_new = new GMlib::Test_New<float>(3);
       //fish one call with Blending spline curve
       auto bspline_new = new GMlib::MyBlendingSplineCurve<float>(test_new,6);
       bspline_new-> toggleDefaultVisualizer();
       bspline_new-> sample(60,0);
       bspline_new->setColor(GMlib::GMcolor::blue());
       this->scene()-> insert(bspline_new);
       bspline_new->setLineWidth(5);

//      auto test = new GMlib::Face_New<float>(3);
//       //fish one call with Blending spline curve
//       auto bspline_new = new GMlib::MyBlendingSplineCurve<float>(test,6);
//       bspline_new-> toggleDefaultVisualizer();
//       bspline_new-> sample(60,0);
//       bspline_new->setColor(GMlib::GMcolor::blue());
//       this->scene()-> insert(bspline_new);
//       bspline_new->setLineWidth(5);
}




void Scenario::cleanupScenario() {

}




void Scenario::callDefferedGL() {

  GMlib::Array< const GMlib::SceneObject*> e_obj;
  this->scene()->getEditedObjects(e_obj);

  for(int i=0; i < e_obj.getSize(); i++)
    if(e_obj(i)->isVisible()) e_obj[i]->replot();
}



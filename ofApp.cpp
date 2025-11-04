
//--------------------------------------------------------------
// CS 134 - Final Project
// Nathan Wong
// 05-18-2023

#include "ofApp.h"
#include "Util.h"
#include <glm/gtx/intersect.hpp>


//--------------------------------------------------------------
// setup scene, lighting, state and load geometry
//
void ofApp::setup(){
	bWireframe = false;
	bDisplayPoints = false;
	bAltKeyDown = false;
	bCtrlKeyDown = false;
	bLanderLoaded = false;
	bTerrainSelected = true;
	landerBounds = Box();
//	ofSetWindowShape(1024, 768);
	easy_cam.setDistance(80);
	easy_cam.setNearClip(.1);
	easy_cam.setFov(65.5);   // approx equivalent to 28mm in 35mm format
	ofSetVerticalSync(true);
	easy_cam.disableMouseInput();

	lander_cam.setFov(65.5);
	lander_cam.setNearClip(0.1);
	lander_cam.lookAt(glm::vec3(0, -1, 0));

	tracking_cam.setFov(65.5);
	tracking_cam.setNearClip(0.1);
	tracking_cam.setPosition(glm::vec3(-130, 25, -30));

	tracking_cam2.setFov(65.5);
	tracking_cam2.setNearClip(0.1);
	tracking_cam2.setPosition(glm::vec3(-145, 3, 20));

	tracking_cam3.setFov(65.5);
	tracking_cam3.setNearClip(0.1);
	tracking_cam3.setPosition(glm::vec3(10,0,10));

	current_cam = &easy_cam;

	ofEnableSmoothing();
	ofEnableDepthTest();

	// setup rudimentary lighting 
	//
	initLightingAndMaterials();

	//mars.loadModel("geo/mars-low-5x-v2.obj");
	mars.loadModel("geo/moon-houdini.obj");

	mars.setScaleNormalization(false);

	lander.loadModel("geo/lander.obj");
	bLanderLoaded = true;
	lander.setScaleNormalization(false);
	lander.setPosition(0, 5, 0);
	lander_physics = new PlayerPhysics(glm::vec3(0,5,0));

	// load textures
	//
	if (!ofLoadImage(particleTex, "images/dot.png")) {
		cout << "Particle Texture File: images/dot.png not found" << endl;
		ofExit();
	}

	// font loading
	if (!game_font.load("fonts/times.ttf", 12))
	{
		cout << "Can't open game font" << endl;
		ofExit();
	}

	if (!gameover_font.load("fonts/times.ttf", 36))
	{
		cout << "Can't open game over font" << endl;
		ofExit();
	}
	// background loading
	if (!background_image.load("images/earthspace.jpg"))
	{
		cout << "Can't open background image" << endl;
		ofExit();
	}

	// game sound loading
	if (!lander_movement_sound.load("sounds/Explosion1.wav"))
	{
		cout << "Can't open movement sound file" << endl;
		ofExit();
	}
	if (!lander_explosion_sound.load("sounds/Explosion4.wav"))
	{
		cout << "Can't open explosion sound file" << endl;
		ofExit();
	}


	// COULD NOT GET SHADER TO LOAD :(
	// I REALLY TRIED

	// load the shader
	//

	//#ifdef TARGET_OPENGLES
	//	shader.load("shaders_gles/shader");
	//#else
	//	shader.load("shaders/shader");
	//#endif

	//  Create Octree for testing.
	//
	
	octree.create(mars.getMesh(0), 40);
	
	cout << "Number of Verts: " << mars.getMesh(0).getNumVertices() << endl;

	//testBox = Box(Vector3(3, 3, 0), Vector3(5, 5, 2));

	// lander particle emitters (movement and explosion)
	//

	TurbulenceForce* turbForce_emitter = new TurbulenceForce(ofVec3f(0, 0, 0), ofVec3f(0, 0, 0));
	GravityForce* gravityForce_emitter = new GravityForce(ofVec3f(0, -10, 0));
	ImpulseRadialForce* radialForce_emitter = new ImpulseRadialForce(10);

	lander_emitter = new ParticleEmitter();
	lander_emitter->sys->addForce(turbForce_emitter);
	lander_emitter->sys->addForce(gravityForce_emitter);
	lander_emitter->sys->addForce(radialForce_emitter);
	lander_emitter->setVelocity(ofVec3f(0, -1, 0));
	lander_emitter->setPosition(lander_physics->pos + glm::vec3(0, 0.5, 0));

	lander_emitter->setOneShot(false);
	lander_emitter->setEmitterType(RadialEmitter);
	lander_emitter->setGroupSize(500);
	lander_emitter->setRandomLife(true);
	lander_emitter->setLifespanRange(ofVec2f(0.3, 0.7));
	lander_emitter->setParticleRadius(0.1);
	lander_emitter->setMass(10);
	lander_emitter->setDamping(0.99);
	lander_emitter->setRate(100);

	TurbulenceForce* turbForce_explosion = new TurbulenceForce(ofVec3f(-20,-20,-20), ofVec3f(20, 20, 20));
	GravityForce* gravityForce_explosion = new GravityForce(ofVec3f(0, -MOON_GRAVITY, 0));
	ImpulseRadialForce* radialForce_explosion = new ImpulseRadialForce(2000);

	lander_explosion = new ParticleEmitter();

	lander_explosion->sys->addForce(turbForce_explosion);
	lander_explosion->sys->addForce(gravityForce_explosion);
	lander_explosion->sys->addForce(radialForce_explosion);
	lander_explosion->setVelocity(ofVec3f(0, 0, 0));
	lander_explosion->setPosition(lander_physics->pos);

	lander_explosion->setOneShot(true);
	lander_explosion->setEmitterType(RadialEmitter);
	lander_explosion->setGroupSize(1000);
	lander_explosion->setRandomLife(true);
	lander_explosion->setLifespanRange(ofVec2f(4, 4));
	lander_explosion->setParticleRadius(0.1);
	lander_explosion->setMass(1);
	lander_explosion->setDamping(0.99);

	// Light setup
	light_1.setup();
	light_1.enable();
	light_1.setPosition(0, 5, 0);
	light_1.setAreaLight(100, 100);

	light_2.setup();
	light_2.enable();
	light_2.setSpotlight();
	light_2.setPosition(-145, 15, 20);
	light_2.rotate(90, ofVec3f(-1, 0, 0));
	light_2.setAttenuation(1, 0.01, 0.01);
	light_2.setAmbientColor(ofColor::green);
	light_2.setDiffuseColor(ofColor::green);
	light_2.setSpecularColor(ofColor::green);

	light_2.setAreaLight(10, 10);

	light_3.setup();
	light_3.enable();
	light_3.setPosition(-100, 15, -100);
	light_3.setAreaLight(100, 100);

	light_4.setup();
	light_4.enable();
	light_4.setPosition(-150, 5, 100);
	light_4.setAreaLight(100, 100);


	win_sphere = Sphere(glm::vec3(-145, 0, 20), 20);
	cout << easy_cam.getPosition() << endl;
}
 
void ofApp::gameCreate()
{
	fuel = 120000;

	easy_cam.setDistance(80);
	easy_cam.setPosition(glm::vec3(0,0,80));
	current_cam = &easy_cam;

	lander.setPosition(0, 5, 0);
	lander_physics = new PlayerPhysics(glm::vec3(0, 5, 0));
	lander_emitter->stop();
	lander_emitter->sys->reset();

	lander_explosion->stop();
	lander_emitter->sys->reset();

	bGameOver = false;
	bGameWin = false;
}

//--------------------------------------------------------------
// incrementally update scene (animation)
//
void ofApp::update() {
	// camera 
	lander_cam.setPosition(lander_physics->pos + glm::vec3(0.5, 0.1, 0));
	tracking_cam.lookAt(lander_physics->pos);
	tracking_cam2.lookAt(lander_physics->pos);
	tracking_cam3.lookAt(lander_physics->pos);

	if (bLookAtLander && current_cam == &easy_cam)
		setCameraTarget();	// retarget camera to lander


	// particle emitter

	lander_emitter->setPosition(lander_physics->pos + glm::vec3(0, 0.5, 0));
	lander_emitter->update();

	if (lander_emitter->started && ofGetElapsedTimeMillis() > emitter_started_time + 500)	// emitter will emit for 500 ms
	{
		lander_emitter->stop();
	}

	lander_explosion->setPosition(lander_physics->pos);
	lander_explosion->update();

	// change explosion color
	for (int i = 0; i < lander_explosion->sys->particles.size(); i+=3)
	{
		lander_explosion->sys->particles[i].color = ofColor::indianRed;
		lander_explosion->sys->particles[i+1].color = ofColor::orangeRed;
		lander_explosion->sys->particles[i+2].color = ofColor::lightGoldenRodYellow;
	}


	// lander physics
	lander.setPosition(lander_physics->pos.x, lander_physics->pos.y, lander_physics->pos.z);
	lander.setRotation(0, lander_physics->rot, 0, 1, 0);

	lander_physics->integrate();

	lander_physics->force = glm::vec3(0, 0, 0);		// force zero	
	lander_physics->angularForce = 0;				// angular force zero




	// altitude calculation

	if (!bHideAGL)		
	{
		Ray lander_ray = Ray(Vector3(lander.getPosition().x, lander.getPosition().y, lander.getPosition().z),
							Vector3(0,-0.1,0));

		if (octree.intersect(lander_ray, octree.root, selectedNode)) {

			pointRet = octree.mesh.getVertex(selectedNode.points[0]);
		}
		agl = lander.getPosition().y - pointRet.y;
	}

	// lander box
	ofVec3f min = lander.getSceneMin() + lander.getPosition();
	ofVec3f max = lander.getSceneMax() + lander.getPosition();

	landerBounds = Box(Vector3(min.x, min.y, min.z), Vector3(max.x, max.y, max.z));

	// collision detection

	colNodeList.clear();
	colBoxList.clear();
	octree.intersect(landerBounds, octree.root, colBoxList, colNodeList);

	float magnitude_velocity = glm::length(lander_physics->velocity);



	// if collision detected
	if (colBoxList.size() > 0)
	{
		glm::vec3 avg_surface_normal = glm::vec3(0, 0, 0);
		for (int i = 0; i < colNodeList.size(); i++)
		{
			avg_surface_normal += octree.mesh.getNormal(colNodeList[i].points[0]);
		}
		avg_surface_normal = glm::normalize(avg_surface_normal);	// calculates average of all surface normal surface

		if (magnitude_velocity > 2.2)	// ship explodes and catapults away if velocity too high
		{
			glm::vec3 impulse_force = (1 + restitution) * (glm::dot(-lander_physics->velocity, avg_surface_normal) * avg_surface_normal * 200);
			impulse_force.y = abs(impulse_force.y);
			lander_physics->force += impulse_force;
			bExploded = true;
		}
		else
		{
			// stop lander moving
			lander_physics->force = glm::vec3(0, 0, 0);
			lander_physics->acceleration = glm::vec3(0, 0, 0);
			lander_physics->velocity = glm::vec3(0, 0, 0);

			// move lander to stop it from clipping in the terrain
			lander_physics->force += avg_surface_normal * glm::vec3(3, 3, 3);

			btouchingfloor = true;
		}
		// check win condition
		for (int i = 0; i < colBoxList.size(); i++)	// loop through collision boxes
		{
			if (win_sphere.inside(glm::vec3(colBoxList[i].center().x(), colBoxList[i].center().y(), colBoxList[i].center().z())))	// if boxes are in the sphere
			{
				bGameWin = true;
				bGameStarted = false;
				break;
			}
		}
	}
	// collision not detected 
	else
		btouchingfloor = false;





	// explosion
	if (bExploded)
	{
		lander_explosion->sys->reset();
		lander_explosion->start();
		lander_explosion_sound.play();
		bGameOver = true;
		bExploded = false;
		bGameStarted = false;
	}


	//=====================================================================================================================
	// GAME START
	//=====================================================================================================================
	if (!bGameStarted) return;

	lander_physics->force += glm::vec3(0, -MOON_GRAVITY, 0);	// Moon Gravity on lander 

	if (fuel <= 0)
	{
		fuel = 0;
		lander_physics->velocity += glm::vec3(0, 100, 0);
		bExploded = true;
	}


}
//--------------------------------------------------------------
void ofApp::draw() {
	glDepthMask(false);
	background_image.draw(0, 0, ofGetWindowWidth(), ofGetWindowHeight());
	glDepthMask(true);

	ofEnableBlendMode(OF_BLENDMODE_ADD);
	ofEnablePointSprites();

	current_cam->begin();

	//glDepthMask(GL_FALSE);

	ofPushMatrix();

	// ofDrawSphere(lander_cam.getPosition(), 0.1);

	ofEnableLighting();              // shaded mode
	mars.drawFaces();
	ofMesh mesh;
	lander.drawFaces();

	//light_1.draw();
	//light_2.draw();
	//light_3.draw();

	// lander_physics->draw();


	// Octree::drawBox(landerBounds);


	// recursively draw octree
	//
	ofDisableLighting();
	int level = 0;
	//	ofNoFill();

	/*
	// Test AGL Drawing
	ofSetColor(ofColor::limeGreen);
	ofDrawSphere(pointRet, 1);
	ofSetColor(ofColor::white);
	*/

	if (bDisplayOctree) {
		ofNoFill();
		ofSetColor(ofColor::white);
		octree.draw(10, 0);
	}

	//ofDrawSphere(win_sphere.pos, win_sphere.radius);

	/*
	// Test Box intersection Drawing
	ofSetColor(ofColor::purple);
	for (int i = 0; i < colBoxList.size(); i++) {
		Octree::drawBox(colBoxList[i]);
	}
	ofSetColor(ofColor::white);
	*/


	
	ofNoFill();

	ofPopMatrix();
	current_cam->end();

	shader.begin();
	current_cam->begin();
	loadVbo();

	lander_explosion->draw();

	if (current_cam != &lander_cam)
		lander_emitter->draw();

	particleTex.bind();
	vbo.draw(GL_POINTS, 0, (int)lander_emitter->sys->particles.size());
	particleTex.unbind();
	current_cam->end();
	shader.end();


	ofDisablePointSprites();
	ofDisableBlendMode();
	ofEnableAlphaBlending();

	if (bGameOver)
	{
		char gameOverStr[255];
		sprintf(gameOverStr, "GAME OVER!");
		ofSetColor(ofColor::red);
		gameover_font.drawString(gameOverStr, ofGetWindowWidth()/2, ofGetWindowHeight()/2);
		ofSetColor(ofColor::white);
	}

	else if (bGameWin)
	{
		char gameOverStr[255];
		sprintf(gameOverStr, "YOU WIN!");
		ofSetColor(ofColor::green);
		gameover_font.drawString(gameOverStr, ofGetWindowWidth() / 2, ofGetWindowHeight() / 2);
		ofSetColor(ofColor::white);
	}

	if (!bHideAGL) 
	{
		char aglStr[255];
		sprintf(aglStr, "Altitude (AGL): %.3f", agl);
		game_font.drawString(aglStr, 0, 25);
	}
	if (!bHideFPS)
	{
		char fpsStr[255];
		sprintf(fpsStr, "Frame Rate: %.2f fps", ofGetFrameRate());
		game_font.drawString(fpsStr, ofGetWindowWidth() - 150, 25);
	}

	char fuelStr[255];
	sprintf(fuelStr, "Lander Fuel: %.2f seconds", fuel/1000.0);
	game_font.drawString(fuelStr, 0, 75);

}


// 
// Draw an XYZ axis in RGB at world (0,0,0) for reference.
//
void ofApp::drawAxis(ofVec3f location) {

	ofPushMatrix();
	ofTranslate(location);

	ofSetLineWidth(1.0);

	// X Axis
	ofSetColor(ofColor(255, 0, 0));
	ofDrawLine(ofPoint(0, 0, 0), ofPoint(1, 0, 0));
	

	// Y Axis
	ofSetColor(ofColor(0, 255, 0));
	ofDrawLine(ofPoint(0, 0, 0), ofPoint(0, 1, 0));

	// Z Axis
	ofSetColor(ofColor(0, 0, 255));
	ofDrawLine(ofPoint(0, 0, 0), ofPoint(0, 0, 1));

	ofPopMatrix();
}

void ofApp::landerMovement()
{
	fuel -= ofGetLastFrameTime()*1000;
	lander_physics->bThrust = true;

	lander_emitter->sys->reset();
	lander_emitter->start();

	emitter_started_time = ofGetElapsedTimeMillis();

	if (!lander_movement_sound.isPlaying())
		lander_movement_sound.play();

}

void ofApp::keyPressed(int key) {
	// game keys
	switch (key) {

	case 'B':
	case 'b':
	case 'C':
	case 'c':
		if (easy_cam.getMouseInputEnabled()) easy_cam.disableMouseInput();
		else easy_cam.enableMouseInput();
		break;
	case ' ':
		gameCreate();
		bGameStarted = !bGameStarted;
		break;
	case 'F':
	case 'f':
		ofToggleFullscreen();
		break;
	case 'H':
	case 'h':
		fuel = 1000;
		break;
	case 'L':
	case 'l':
	case 'O':
	case 'o':
		bDisplayOctree = !bDisplayOctree;
		break;
	case 'r':
		easy_cam.reset();
		break;
	case 't':
		bLookAtLander = !bLookAtLander;
		break;
	case 'u':	
		lander_physics->pos = glm::vec3(-148, 3, 30);
		break;
	case 'v':
		togglePointsDisplay();
		break;
	case 'V':
		break;
	case OF_KEY_F1:
		if (current_cam == &lander_cam)
			current_cam = &easy_cam;
		else
			current_cam = &lander_cam;
		break;
	case OF_KEY_F2:
		if (current_cam == &tracking_cam)
			current_cam = &easy_cam;
		else
			current_cam = &tracking_cam;
		break;
	case OF_KEY_F3:
		if (current_cam == &tracking_cam2)
			current_cam = &easy_cam;
		else
			current_cam = &tracking_cam2;
		break;
	case OF_KEY_F4:
		if (current_cam == &tracking_cam3)
			current_cam = &easy_cam;
		else
			current_cam = &tracking_cam3;
		break;

	case OF_KEY_F10:
		bHideAGL = !bHideAGL;
		break;
	case OF_KEY_F11:
		bHideFPS = !bHideFPS;
		break;

	case OF_KEY_ALT:
		easy_cam.enableMouseInput();
		bAltKeyDown = true;
		break;
	case OF_KEY_CONTROL:
		bCtrlKeyDown = true;
		break;
	case OF_KEY_SHIFT:
		savePicture();
		break;
	case OF_KEY_DEL:
		break;
	default:
		break;
	}

	//=====================================================================================================================
	// GAME START
	//=====================================================================================================================
	if (!bGameStarted) return;

	// movement keys
	switch (key) {

	case OF_KEY_LEFT:
		landerMovement();
		lander_physics->force = lander_physics->heading(glm::vec3(1, 0, 0)) * 25;
		break;

	case OF_KEY_RIGHT:
		landerMovement();
		lander_physics->force = lander_physics->heading(glm::vec3(1, 0, 0)) * -25;
		break;

	case OF_KEY_UP:
		landerMovement();
		lander_physics->force = lander_physics->heading(glm::vec3(0, 0, 1)) * -25;
		break;

	case OF_KEY_DOWN:
		landerMovement();
		lander_physics->force = lander_physics->heading(glm::vec3(0, 0, 1)) * 25;
		break;

	case 'w':
		landerMovement();
		lander_physics->force = lander_physics->heading(glm::vec3(0, 1, 0)) * 25;
		break;

	case 's':
		landerMovement();
		lander_physics->force = lander_physics->heading(glm::vec3(0, 1, 0)) * -25;
		break;

	case'a':
		landerMovement();
		lander_physics->angularForce = -1000;
		break;

	case 'd':
		landerMovement();
		lander_physics->angularForce = 1000;
		break;
	}


}

void ofApp::toggleWireframeMode() {
	bWireframe = !bWireframe;
}

void ofApp::toggleSelectTerrain() {
	bTerrainSelected = !bTerrainSelected;
}

void ofApp::togglePointsDisplay() {
	bDisplayPoints = !bDisplayPoints;
}

void ofApp::keyReleased(int key) {

	switch (key) {
	
	case OF_KEY_ALT:
		easy_cam.disableMouseInput();
		bAltKeyDown = false;
		break;
	case OF_KEY_CONTROL:
		bCtrlKeyDown = false;
		break;
	case OF_KEY_SHIFT:
		break;
	default:
		break;

	}
}



//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

	
}


//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button) {

	// if moving camera, don't allow mouse interaction
	if (easy_cam.getMouseInputEnabled()) return;

	// if game started, don't allow mouse interaction
	if (bGameStarted) return;

	glm::vec3 origin = easy_cam.getPosition();
	glm::vec3 mouseWorld = easy_cam.screenToWorld(glm::vec3(mouseX, mouseY, 0));
	glm::vec3 mouseDir = glm::normalize(mouseWorld - origin);

	ofVec3f min = lander.getSceneMin() + lander.getPosition();
	ofVec3f max = lander.getSceneMax() + lander.getPosition();

	Box bounds = Box(Vector3(min.x, min.y, min.z), Vector3(max.x, max.y, max.z));
	bool hit = bounds.intersect(Ray(Vector3(origin.x, origin.y, origin.z), Vector3(mouseDir.x, mouseDir.y, mouseDir.z)), 0, 10000);
	if (hit) {
		bLanderSelected = true;
		mouseDownPos = getMousePointOnPlane(lander.getPosition(), easy_cam.getZAxis());
		mouseLastPos = mouseDownPos;
		bInDrag = true;
	}
	else {
		bLanderSelected = false;
	}

}



//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button) {

	// if moving camera, don't allow mouse interaction
	if (easy_cam.getMouseInputEnabled()) return;

	// if game started, don't allow mouse interaction
	if (bGameStarted) return;

	if (bInDrag) {

		glm::vec3 landerPos = lander.getPosition();

		glm::vec3 mousePos = getMousePointOnPlane(landerPos, easy_cam.getZAxis());
		glm::vec3 delta = mousePos - mouseLastPos;

		landerPos += delta;
		lander_physics->pos = glm::vec3(landerPos.x, landerPos.y, landerPos.z);
		mouseLastPos = mousePos;
	}


}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button) {
	bInDrag = false;
}



// Set the camera to use the selected point as it's new target
//  
void ofApp::setCameraTarget() {
	easy_cam.lookAt(lander_physics->pos);
}


//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}



//--------------------------------------------------------------
// setup basic ambient lighting in GL  (for now, enable just 1 light)
//
void ofApp::initLightingAndMaterials() {

	static float ambient[] =
	{ .5f, .5f, .5, 1.0f };
	static float diffuse[] =
	{ 1.0f, 1.0f, 1.0f, 1.0f };

	static float position[] =
	{5.0, 5.0, 5.0, 0.0 };

	static float lmodel_ambient[] =
	{ 1.0f, 1.0f, 1.0f, 1.0f };

	static float lmodel_twoside[] =
	{ GL_TRUE };


	glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
	glLightfv(GL_LIGHT0, GL_POSITION, position);

	glLightfv(GL_LIGHT1, GL_AMBIENT, ambient);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse);
	glLightfv(GL_LIGHT1, GL_POSITION, position);


	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, lmodel_ambient);
	glLightModelfv(GL_LIGHT_MODEL_TWO_SIDE, lmodel_twoside);

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
//	glEnable(GL_LIGHT1);
	glShadeModel(GL_SMOOTH);
} 

void ofApp::savePicture() {
	ofImage picture;
	picture.grabScreen(0, 0, ofGetWidth(), ofGetHeight());
	picture.save("screenshot.png");
	cout << "picture saved" << endl;
}

//--------------------------------------------------------------
//
// support drag-and-drop of model (.obj) file loading.  when
// model is dropped in viewport, place origin under cursor
//
void ofApp::dragEvent2(ofDragInfo dragInfo) {

	ofVec3f point;
	mouseIntersectPlane(ofVec3f(0, 0, 0), easy_cam.getZAxis(), point);
	if (lander.loadModel(dragInfo.files[0])) {
		lander.setScaleNormalization(false);
//		lander.setScale(.1, .1, .1);
	//	lander.setPosition(point.x, point.y, point.z);
		lander.setPosition(1, 1, 0);

		bLanderLoaded = true;
		for (int i = 0; i < lander.getMeshCount(); i++) {
			bboxList.push_back(Octree::meshBounds(lander.getMesh(i)));
		}

		cout << "Mesh Count: " << lander.getMeshCount() << endl;
	}
	else cout << "Error: Can't load model" << dragInfo.files[0] << endl;
}

bool ofApp::mouseIntersectPlane(ofVec3f planePoint, ofVec3f planeNorm, ofVec3f &point) {
	ofVec2f mouse(mouseX, mouseY);
	ofVec3f rayPoint = easy_cam.screenToWorld(glm::vec3(mouseX, mouseY, 0));
	ofVec3f rayDir = rayPoint - easy_cam.getPosition();
	rayDir.normalize();
	return (rayIntersectPlane(rayPoint, rayDir, planePoint, planeNorm, point));
}

//--------------------------------------------------------------
//
// support drag-and-drop of model (.obj) file loading.  when
// model is dropped in viewport, place origin under cursor
//
void ofApp::dragEvent(ofDragInfo dragInfo) {
	if (lander.loadModel(dragInfo.files[0])) {
		bLanderLoaded = true;
		lander.setScaleNormalization(false);
		lander.setPosition(0, 0, 0);
		cout << "number of meshes: " << lander.getNumMeshes() << endl;
		bboxList.clear();
		for (int i = 0; i < lander.getMeshCount(); i++) {
			bboxList.push_back(Octree::meshBounds(lander.getMesh(i)));
		}

		//		lander.setRotation(1, 180, 1, 0, 0);

				// We want to drag and drop a 3D object in space so that the model appears 
				// under the mouse pointer where you drop it !
				//
				// Our strategy: intersect a plane parallel to the camera plane where the mouse drops the model
				// once we find the point of intersection, we can position the lander/lander
				// at that location.
				//

				// Setup our rays
				//
		glm::vec3 origin = easy_cam.getPosition();
		glm::vec3 camAxis = easy_cam.getZAxis();
		glm::vec3 mouseWorld = easy_cam.screenToWorld(glm::vec3(mouseX, mouseY, 0));
		glm::vec3 mouseDir = glm::normalize(mouseWorld - origin);
		float distance;

		bool hit = glm::intersectRayPlane(origin, mouseDir, glm::vec3(0, 0, 0), camAxis, distance);
		if (hit) {
			// find the point of intersection on the plane using the distance 
			// We use the parameteric line or vector representation of a line to compute
			//
			// p' = p + s * dir;
			//
			glm::vec3 intersectPoint = origin + distance * mouseDir;

			// Now position the lander's origin at that intersection point
			//
			glm::vec3 min = lander.getSceneMin();
			glm::vec3 max = lander.getSceneMax();
			float offset = (max.y - min.y) / 2.0;
			lander.setPosition(intersectPoint.x, intersectPoint.y - offset, intersectPoint.z);

			// set up bounding box for lander while we are at it
			//
			landerBounds = Box(Vector3(min.x, min.y, min.z), Vector3(max.x, max.y, max.z));
		}
	}


}

//  intersect the mouse ray with the plane normal to the camera 
//  return intersection point.   (package code above into function)
//
glm::vec3 ofApp::getMousePointOnPlane(glm::vec3 planePt, glm::vec3 planeNorm) {
	// Setup our rays
	//
	glm::vec3 origin = easy_cam.getPosition();
	glm::vec3 camAxis = easy_cam.getZAxis();
	glm::vec3 mouseWorld = easy_cam.screenToWorld(glm::vec3(mouseX, mouseY, 0));
	glm::vec3 mouseDir = glm::normalize(mouseWorld - origin);
	float distance;

	bool hit = glm::intersectRayPlane(origin, mouseDir, planePt, planeNorm, distance);

	if (hit) {
		// find the point of intersection on the plane using the distance 
		// We use the parameteric line or vector representation of a line to compute
		//
		// p' = p + s * dir;
		//
		glm::vec3 intersectPoint = origin + distance * mouseDir;

		return intersectPoint;
	}
	else return glm::vec3(0, 0, 0);
}

void ofApp::loadVbo() {
	if (lander_emitter->sys->particles.size() < 1) return;

	vector<ofVec3f> sizes;
	vector<ofVec3f> points;
	//cout << lander_emitter->sys->particles.size() << endl;
	for (int i = 0; i < lander_emitter->sys->particles.size(); i++) {
		points.push_back(lander_emitter->sys->particles[i].position);
		sizes.push_back(ofVec3f(1));
	}
	// upload the data to the vbo
	//
	int total = (int)points.size();
	vbo.clear();
	vbo.setVertexData(&points[0], total, GL_STATIC_DRAW);
	vbo.setNormalData(&sizes[0], total, GL_STATIC_DRAW);
}
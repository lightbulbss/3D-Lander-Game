#pragma once

#include "ofMain.h"
#include "ofxGui.h"
#include  "ofxAssimpModelLoader.h"
#include "Octree.h"
#include "PlayerPhysics.h"

#define MOON_GRAVITY 1.62

class ofApp : public ofBaseApp{

	public:
		void setup();
		void update();
		void draw();

		void keyPressed(int key);
		void keyReleased(int key);
		void mouseMoved(int x, int y );
		void mouseDragged(int x, int y, int button);
		void mousePressed(int x, int y, int button);
		void mouseReleased(int x, int y, int button);
		void mouseEntered(int x, int y);
		void mouseExited(int x, int y);
		void windowResized(int w, int h);
		void dragEvent2(ofDragInfo dragInfo);
		void dragEvent(ofDragInfo dragInfo);
		void gotMessage(ofMessage msg);
		void drawAxis(ofVec3f);
		void initLightingAndMaterials();
		void savePicture();
		void toggleWireframeMode();
		void togglePointsDisplay();
		void toggleSelectTerrain();
		void setCameraTarget();
		bool mouseIntersectPlane(ofVec3f planePoint, ofVec3f planeNorm, ofVec3f &point);
		bool raySelectWithOctree(ofVec3f &pointRet);
		glm::vec3 ofApp::getMousePointOnPlane(glm::vec3 p , glm::vec3 n);
		void loadVbo();
		void landerMovement();
		void gameCreate();

		// cameras
		ofEasyCam easy_cam;
		ofCamera lander_cam;
		ofCamera tracking_cam;
		ofCamera tracking_cam2;
		ofCamera tracking_cam3;
		ofCamera* current_cam;

		ofxAssimpModelLoader mars, lander;
		ofLight light;
		Box boundingBox, landerBounds;
		vector<Box> colBoxList;
		Octree octree;
		TreeNode selectedNode;
		glm::vec3 mouseDownPos, mouseLastPos;
		glm::vec3 lander_explosion_location = glm::vec3(0, 0, 0);

		ofVec3f selectedPoint;
		ofVec3f intersectPoint;
		ofVec3f pointRet;

		vector<Box> bboxList;
		vector<TreeNode> colNodeList;

		const float selectionRange = 4.0;
		float agl = 0;
		float emitter_started_time = 0; // in ms
		float fuel = 120000;	// in ms

		PlayerPhysics* lander_physics = nullptr;
		Sphere win_sphere;
		// booleans
		bool bInDrag = false;
		bool bLanderSelected = false;
		bool bAltKeyDown;
		bool bCtrlKeyDown;
		bool bWireframe;
		bool bDisplayPoints;
		bool bPointSelected;
		bool bDisplayOctree = false;
		bool bHideAGL = false;
		bool bHideFPS = true;
		bool btouchingfloor = false;
		bool bExploded = false;
		bool bLanderLoaded;
		bool bTerrainSelected;
		bool bGameStarted = false;
		bool bGameOver = false;
		bool bGameWin = false;
		bool bLookAtLander = false;

		// Lights
		//
		ofLight light_1;
		ofLight light_2;
		ofLight light_3;
		ofLight light_4;

		// Particle Emitter
		//
		ParticleEmitter* lander_emitter = nullptr;
		ParticleEmitter* lander_explosion = nullptr;

		// fonts
		ofTrueTypeFont game_font;
		ofTrueTypeFont gameover_font;

		// impulse force 
		float restitution = 1;

		// shaders and textures
		ofVbo vbo;
		ofShader shader;
		ofTexture  particleTex;

		// sounds
		ofSoundPlayer lander_movement_sound;
		ofSoundPlayer lander_explosion_sound;

		ofImage background_image; // background image

		
};

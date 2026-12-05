#include <iostream>
#include <vector>


#include "core/framebuffer.hpp"
#include "io/object.hpp"
#include "render/rasterization.hpp"
#include "platform/runwindow.hpp"

int main() {
	
	std::vector<Model>ModelVector;
	std::vector<Texture>TextureVector;

	Model ISS("/iss.obj");
	ModelVector.push_back(ISS);
	Texture ISSTexture("/iss_body_basecolor.jpg");
	TextureVector.push_back(ISSTexture);

	Model CPU("/circuit-board.obj");
	ModelVector.push_back(CPU);
	Texture CPUTexture("/circuit-board_body_basecolor.jpg");
	TextureVector.push_back(CPUTexture);

	Model Globe("/ringed-planet.obj");
	ModelVector.push_back(Globe);
	Texture GlobeTexture("/ringed-planet_body_basecolor.jpg");
	TextureVector.push_back(GlobeTexture);

	Model Molecule("/glucose-molecule.obj");
	ModelVector.push_back(Molecule);
	Texture MoleculeTexture("/glucose-molecule_body_basecolor.jpg");
	TextureVector.push_back(MoleculeTexture);

	Model Head("/roman_bust.obj");
	ModelVector.push_back(Head);
	Texture HeadTexture("/RomanBust1.png");
	TextureVector.push_back(HeadTexture);

	Framebuffer fb(800, 800);
	fb.init_random_colors();

	///DrawPixelsToPNG(fb, mesh, texture);
	RunWindow(ModelVector, TextureVector, fb);
	return 0;
}
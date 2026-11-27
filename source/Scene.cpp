#include "Scene.h"
#include "Octree.h"

SceneObject* Scene::Intersect(Ray ray, Intersection& isect) const {
	SceneObject* pHitObject = nullptr;
	if (mOctree)
	{
		Primitive* pHitPrimitive = mOctree->RayIntersect(ray, isect);
		if (pHitPrimitive)
		{
			pHitObject = pHitPrimitive->GetSceneObject();
		}
	}
	else
	{
		for (const auto& pSceneObject : mSceneObjects) {
			if (pSceneObject->Intersect(ray, isect)) {
				ray.maxt = isect.t;
				pHitObject = pSceneObject;
			}
		}
	}
	return pHitObject;
}

SceneObject* Scene::CreateSceneObject(const Vector3f& position, const Vector3f& euler, float scale) {
	SceneObject* pSceneObject = new SceneObject(position, euler, scale);
	mSceneObjects.push_back(pSceneObject);
	return pSceneObject;
}

Texture* Scene::GetOrCreateTexture(const std::string& filePath)
{
	if (mTextures.find(filePath) != mTextures.end())
	{
		return mTextures[filePath];
	}

	Texture* pTexture = Texture::CreateFromFile(filePath);
	if (pTexture == nullptr)
		return nullptr;

	mTextures[filePath] = pTexture;
	return pTexture;
}

AABB Scene::GetBounds() const
{
	AABB aabb;
	for (SceneObject* pSceneObject : mSceneObjects)
	{
		AABB bounds = pSceneObject->GetBounds();
		aabb.min = glm::min(aabb.min, bounds.min);
		aabb.max = glm::max(aabb.max, bounds.max);
	}
	return aabb;
}

void Scene::BuildOctree()
{
	mOctree = new Octree(this);
}

Scene::~Scene() {
	if (mOctree)
	{
		delete mOctree;
	}
	for (SceneObject* pSceneObject : mSceneObjects) {
		if (pSceneObject) {
			delete pSceneObject;
		}
	}

	for (Light* pLight : mLights) {
		if (pLight) {
			delete pLight;
		}
	}

	for (auto& pair : mMaterials) {
		delete pair.second;
	}

	for (auto& pair : mTextures)
	{
		delete pair.second;
	}
}

#include "SceneManager.h"
#include "SceneBase.h"
#include "../Source/SceneFactory.h"
#include <DxLib.h>

namespace
{
    std::string* m_currentName;
    std::string* m_nextName;
    SceneBase* m_currentScene;
    SceneFactory* m_factory;

    bool m_exitRequest;
    bool m_sceneChangeRequest;
};

void SceneManager::Init()
{
    m_currentName = new std::string;
    m_nextName = new std::string;
    *m_nextName = "";
    *m_currentName = "";

    m_exitRequest = false;
    m_sceneChangeRequest = false;

    m_factory = new SceneFactory();
    m_currentScene = m_factory->CreateFirst();
}

void SceneManager::Update()
{
    // シーン切り替え要求がある場合
    if (m_sceneChangeRequest)
    {
        // 遷移先の名前を保存
        std::string nextName = *m_nextName;

        // 切り替え要求をリセット
        m_sceneChangeRequest = false;

        // 現在のシーンを削除
        if (m_currentScene != nullptr)
        {
            delete m_currentScene;
            m_currentScene = nullptr;

            ObjectManager::DeleteAllGameObject();
        }

        // 新しいシーンを作成
        m_currentScene = m_factory->Create(nextName);
        *m_currentName = nextName;
    }

    if (m_currentScene != nullptr)
    {
        m_currentScene->Update();
    }
}

void SceneManager::Draw()
{
    if (m_currentScene != nullptr)
    {
        m_currentScene->Draw();
    }
}

void SceneManager::Release()
{
    if (m_currentScene != nullptr)
    {
        delete m_currentScene;
        m_currentScene = nullptr;
    }

    if (m_factory != nullptr)
    {
        delete m_factory;
        m_factory = nullptr;
    }

    delete m_currentName;
    delete m_nextName;
}

void SceneManager::ChangeScene(const std::string& sceneName)
{
    *m_nextName = sceneName;
    m_sceneChangeRequest = true;
}

SceneBase* SceneManager::CurrentScene()
{
    return m_currentScene;
}

void SceneManager::Exit()
{
    m_exitRequest = true;
}

bool SceneManager::IsExit()
{
    return m_exitRequest;
}
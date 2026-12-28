#pragma once
#include <string>
#include <vector>
#include <memory>

class Sample;

class SampleRunner
{
public:
    SampleRunner();
    ~SampleRunner() = default;

    void update(float dt);
    void render(int width, int height);

    void addSample(std::unique_ptr<Sample> pSample);
    void switchToSampleNumber(int num);
    void switchToSampleWithName(const std::string& name);
    void nextSample();

private:
    void _sampleChanged();

    std::vector<std::unique_ptr<Sample>> m_samples;
    Sample* m_pCurrSample;
    int m_currSampleNumber;
};
#pragma once
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <string>

class HLSLErrorChecker
{
public:
    // Compile the shader and return error string if any
    // file: HLSL file path
    // entry: shader entry function, e.g., "VSMain"
    // target: shader model, e.g., "vs_5_0", "ps_5_0"
    // Returns empty string on success, otherwise the compilation error
    static std::string CheckShader(LPCWCHAR file,
        const std::string& entry,
        const std::string& target)
    {
        Microsoft::WRL::ComPtr<ID3DBlob> shaderBlob;
        Microsoft::WRL::ComPtr<ID3DBlob> errorBlob;

        HRESULT hr = D3DCompileFromFile(
            file,
            nullptr,      // optional macros
            nullptr,      // optional include handler
            entry.c_str(),
            target.c_str(),
            0,            // compile flags
            0,            // effect flags
            &shaderBlob,
            &errorBlob
        );

        if (FAILED(hr))
        {
            if (errorBlob)
                return std::string((char*)errorBlob->GetBufferPointer());
            else
                return "Unknown shader compilation error.";
        }

        // Compilation succeeded
        return "";
    }
};

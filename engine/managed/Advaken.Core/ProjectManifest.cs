using System.Text.Json;
using System.Text.Json.Serialization;
namespace Advaken.Core;
public sealed class ProjectManifest {
[JsonPropertyName("name")] public string Name {get;init;}="";
[JsonPropertyName("version")] public string Version {get;init;}="";
[JsonPropertyName("packageName")] public string PackageName {get;init;}="";
[JsonPropertyName("entryScene")] public string EntryScene {get;init;}="";
[JsonPropertyName("minSdk")] public int MinSdk {get;init;}=26;
[JsonPropertyName("targetSdk")] public int TargetSdk {get;init;}=34;
[JsonPropertyName("orientation")] public string Orientation {get;init;}="landscape";
[JsonPropertyName("icon")] public string Icon {get;init;}="";
[JsonPropertyName("engineVersion")] public string EngineVersion {get;init;}="";
public static ProjectManifest Load(string path)=>JsonSerializer.Deserialize<ProjectManifest>(File.ReadAllText(path))??throw new InvalidDataException("Manifest JSON empty.");
}
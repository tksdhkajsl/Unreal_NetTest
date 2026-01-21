// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/NetPickup.h"
#include "State/NetPlayerState.h" // 점수를 올리기 위해 헤더 포함
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ANetPickup::ANetPickup()
{
	// Tick 함수 활성화 (아이템 회전 연출용)
	PrimaryActorTick.bCanEverTick = true;

	// 1. 네트워크 복제 설정 
	// 이 액터가 서버에서 생성/삭제되면 클라이언트도 똑같이 처리됨
	bReplicates = true;

	// 2. 충돌 컴포넌트 설정 (루트)
	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	RootComponent = SphereComponent;
	SphereComponent->InitSphereRadius(50.0f); // 반지름 50
	SphereComponent->SetCollisionProfileName(TEXT("OverlapAllDynamic")); // 겹침 감지용 프로필

	// 3. 메시 컴포넌트 설정
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComponent->SetupAttachment(RootComponent);
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision); // 메시는 충돌 계산 안 함 (Sphere가 담당)

}

// Called when the game starts or when spawned
void ANetPickup::BeginPlay()
{
	Super::BeginPlay();

	// 서버에서만 충돌 이벤트를 바인딩	
	if (HasAuthority())
	{
		SphereComponent->OnComponentBeginOverlap.AddDynamic(this, &ANetPickup::OnOverlapBegin);
	}
}


void ANetPickup::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 아이템이 제자리에서 빙글빙글 돌도록 연출 
	AddActorLocalRotation(FRotator(0.0f, 90.0f * DeltaTime, 0.0f));
}

void ANetPickup::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// 서버인지 다시 한 번 확인 (이중 안전장치)
	if (!HasAuthority()) return;

	// 충돌한 대상이 폰(캐릭터)인지 확인
	APawn* Pawn = Cast<APawn>(OtherActor);
	if (Pawn)
	{
		// 폰에서 PlayerState 가져오기
		ANetPlayerState* PS = Pawn->GetPlayerState<ANetPlayerState>();
		if (PS)
		{
			// 1. 점수 추가 (PlayerState 내부에서 처리)
			PS->AddScore(1);
			UE_LOG(LogTemp, Log, TEXT("Player %s acquired a pickup!"), *Pawn->GetName());

			// 2. 아이템 삭제
			// 서버에서 Destroy를 호출하면, bReplicates = true 설정 덕분에
			// 모든 클라이언트에서도 자동으로 이 액터가 제거
			Destroy();
		}
	}
}

